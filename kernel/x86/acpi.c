#include <stddef.h>
#include <stdint.h>
#include <unistd.h>

#include <acpi.h>
#include <align.h>
#include <checksum.h>
#include <lapic.h>
#include <mm.h>
#include <paging.h>
#include <panic.h>
#include <string.h>

typedef struct {
	char sig[8];
	uint8_t sum;
	char oem_id[6];
	uint8_t revision;
	uint32_t rsdt;
} RSDP;

typedef struct {
	RSDP rsdp;
	uint32_t size;
	uint64_t xsdt;
	uint8_t sum;
	uint8_t reserved[3];
} XSDP;

typedef struct {
	char sig[4];
	uint32_t size;
	uint8_t revision;
	uint8_t sum;
	char oem_id[6];
	char oem_table_id[8];
	uint32_t oem_revision;
	uint32_t creator_id;
	uint32_t creator_revision;
} SDTHeader;

typedef struct {
	SDTHeader header;
	uint32_t addr;
	uint32_t flags;
} MADTHeader;

typedef struct {
	uint8_t type;
	uint8_t size;
} MADTEntry;

typedef struct {
	MADTEntry header;
	uint8_t processor_id;
	uint8_t lapic_id;
	uint32_t flags;
} MADTEntry0;

typedef struct {
	MADTEntry header;
	uint16_t reserved;
	uint64_t addr_override;
} MADTEntry5;

static void *find_rsdp(size_t addr, const size_t end){
	RSDP *rsdp;
	XSDP *xsdp;
	uint8_t sum;

	while(addr < end){
		rsdp = (RSDP *)addr;

		if(memcmp(rsdp->sig, "RSD PTR ", 8) == 0){
			sum = checksum(rsdp, sizeof(RSDP));

			if(rsdp->revision >= 2){
				xsdp = (XSDP *)rsdp;
				sum = checksum(xsdp, sizeof(XSDP));
			}

			if(sum == 0){
				return rsdp;
			}
		}

		addr += 16;
	}

	return 0;
}

static void *map_sdt(const uint64_t paddr){
	size_t vaddr = align((size_t)bump_kbreak(0), PAGE);
	SDTHeader *vsdt = (SDTHeader *)(vaddr + (size_t)(paddr & PAGE_MASK));
	uint64_t frame = paddr & (uint64_t)~PAGE_MASK;

	while((size_t)bump_kbreak(0) < (size_t)vsdt + sizeof(SDTHeader)){
		map_kbreak(frame, PRESENT);
		frame += PAGE;
	}

	while((size_t)bump_kbreak(0) < (size_t)vsdt + vsdt->size){
		map_kbreak(frame, PRESENT);
		frame += PAGE;
	}

	return (void *)vsdt;
}

static void handle_madt(const SDTHeader *sdt){
	size_t addr;
	MADTHeader *madt_header = (MADTHeader *)sdt;
	MADTEntry *madt_entry;
	MADTEntry0 *madt_entry0;
	MADTEntry5 *madt_entry5;

	if(memcmp(sdt->sig, "APIC", 4) != 0){
		return;
	}

	if(checksum(sdt, sdt->size) != 0){
		return;
	}

	addr = (size_t)madt_header + sizeof(MADTHeader);
	set_lapic_frame(madt_header->addr);

	while(addr < (size_t)sdt + sdt->size){
		madt_entry = (MADTEntry *)addr;

		switch(madt_entry->type){
		case 0:
			madt_entry0 = (MADTEntry0 *)madt_entry;

			if(madt_entry0->flags & 1){
				register_lapic_id(madt_entry0->lapic_id);
				break;
			}

			if(madt_entry0->flags & 2){
				register_lapic_id(madt_entry0->lapic_id);
			}

			break;
		case 5:
			madt_entry5 = (MADTEntry5 *)madt_entry;
			set_lapic_frame(madt_entry5->addr_override);
		}

		addr += madt_entry->size;
	}
}

static void handle_sdts(uint64_t sdt){
	sdt = (uint64_t)map_sdt(sdt);
	handle_madt((void *)sdt);

	// Here we could handle other SDTs as well.
}

static void handle_rsdt(const SDTHeader *sdt){
	size_t n = (sdt->size - sizeof(SDTHeader)) / 4;
	uint32_t *sdts = (uint32_t *)((size_t)sdt + sizeof(SDTHeader));

	if(memcmp(sdt->sig, "RSDT", 4) != 0){
		panic("RSDT signature not valid");
	}

	if(checksum(sdt, sdt->size) != 0){
		panic("RSDT checksum not valid");
	}

	while(n){
		handle_sdts(*sdts);
		sdts++;
		n--;
	}
}

static void handle_xsdt(const SDTHeader *sdt){
	size_t n = (sdt->size - sizeof(SDTHeader)) / 8;
	uint64_t *sdts = (uint64_t *)((size_t)sdt + sizeof(SDTHeader));

	if(memcmp(sdt->sig, "XSDT", 4) != 0){
		panic("XSDT signature not valid");
	}

	if(checksum(sdt, sdt->size) != 0){
		panic("XSDT checksum not valid");
	}

	while(n){
		handle_sdts(*sdts);
		sdts++;
		n--;
	}
}

void parse_acpi(void){
	RSDP *rsdp;
	XSDP *xsdp;
	size_t ebda = (size_t) *(uint16_t *)0x40E << 4;
	size_t old_kbreak = align((size_t)bump_kbreak(0), PAGE);

	if(!(rsdp = find_rsdp(ebda, ebda + 1024))){
		rsdp = find_rsdp(0xE0000, 0x100000);
	}

	if(!rsdp){
		panic("RSDP/XSDP not found");
	}

	if(rsdp->revision < 2){
		handle_rsdt(map_sdt(rsdp->rsdt));
	}else{
		xsdp = (XSDP *)rsdp;
		handle_xsdt(map_sdt(xsdp->xsdt));
	}

	while(old_kbreak < (size_t)bump_kbreak(0)){
		unmap_kbreak();
	}
}
