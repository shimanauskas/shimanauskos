#include <stddef.h>
#include <stdint.h>

#include <checksum.h>
#include <panic.h>

#include <arch/x86/paging.h>
#include <arch/x86/vmm.h>

#include <platform/pc/acpi/acpi.h>
#include <platform/pc/acpi/madt.h>

#define SIG_RSD_PTR_ 0x2052545020445352
#define SIG_RSDT 0x54445352
#define SIG_XSDT 0x54445358
#define SIG_APIC 0x43495041

typedef struct {
	uint64_t sig;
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

static size_t find_rsdp(size_t addr, size_t end){
	const RSDP *rsdp;
	const XSDP *xsdp;
	uint8_t sum;

	while(addr < end){
		rsdp = (RSDP *)addr;

		if(rsdp->sig == SIG_RSD_PTR_){
			sum = checksum(rsdp, sizeof(RSDP));

			if(sum == 0 && rsdp->revision >= 2){
				xsdp = (XSDP *)rsdp;
				sum = (uint8_t)~sum;

				if(xsdp->size >= sizeof(XSDP)){
					sum = checksum(xsdp, xsdp->size);
				}
			}

			if(sum == 0){
				return (size_t)rsdp;
			}
		}

		addr += 16;
	}

	return 0;
}

static void *map_sdt(uint64_t sdt_paddr){
	const SDTHeader *sdt = (SDTHeader *)(kbreak + (sdt_paddr & PAGE_MASK));

	while(kbreak < (size_t)sdt + sizeof(SDTHeader)){
		map_kbreak(sdt_paddr, PAGE_PRESENT);
		sdt_paddr += PAGE_SIZE;
	}

	if(sdt->size < sizeof(SDTHeader)){
		panic("SDT size incorrect");
	}

	while(kbreak < (size_t)sdt + sdt->size){
		map_kbreak(sdt_paddr, PAGE_PRESENT);
		sdt_paddr += PAGE_SIZE;
	}

	if(checksum(sdt, sdt->size) != 0){
		panic("SDT checksum not valid");
	}

	return (void *)sdt;
}

static void handle_sdts(uint64_t sdt_paddr){
	const SDTHeader *sdt = (SDTHeader *)map_sdt(sdt_paddr);

	switch(sdt->sig){
	case SIG_APIC:
		handle_madt((void *)sdt);

		break;

	// Here we could handle other SDTs as well.

	}
}

static void handle_rsdt(const SDTHeader *rsdt){
	const uint32_t *sdts = (uint32_t *)((size_t)rsdt + sizeof(SDTHeader));
	unsigned int n = (rsdt->size - (unsigned int)sizeof(SDTHeader)) / 4;

	if(rsdt->sig != SIG_RSDT){
		panic("RSDT signature not valid");
	}

	while(n){
		handle_sdts(*sdts);
		sdts++;
		n--;
	}
}

static void handle_xsdt(const SDTHeader *xsdt){
	const uint64_t *sdts = (uint64_t *)((size_t)xsdt + sizeof(SDTHeader));
	unsigned int n = (xsdt->size - (unsigned int)sizeof(SDTHeader)) / 8;

	if(xsdt->sig != SIG_XSDT){
		panic("XSDT signature not valid");
	}

	while(n){
		handle_sdts(*sdts);
		sdts++;
		n--;
	}
}

void parse_acpi(void){
	const RSDP *rsdp;
	const XSDP *xsdp;
	const unsigned int ebda = (unsigned int) *(uint16_t *)0x40E << 4;
	const size_t old_kbreak = kbreak;

	if(!(rsdp = (RSDP *)find_rsdp(ebda, ebda + 1024))){
		rsdp = (RSDP *)find_rsdp(0xE0000, 0x100000);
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

	while(old_kbreak < kbreak){
		unmap_kbreak();
	}
}
