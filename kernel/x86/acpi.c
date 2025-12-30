#include <stddef.h>
#include <stdint.h>
#include <acpi.h>
#include <lapic.h>
#include <mm.h>
#include <paging.h>
#include <panic.h>
#include <string.h>

typedef struct {
	char sig[8];
	uint8_t sum;
	char oemid[6];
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
	char oemid[6];
	char oemtableid[8];
	uint32_t oemrevision;
	uint32_t creatorid;
	uint32_t creatorrevision;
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
	uint8_t processorid;
	uint8_t lapicid;
	uint32_t flags;
} MADTEntry0;

typedef struct {
	MADTEntry header;
	uint16_t reserved;
	uint64_t addroverride;
} MADTEntry5;

extern size_t kbreak;
extern uint32_t *lapic;

static uint8_t checksum(const void *src, size_t n){
	uint8_t sum = 0, *s = (uint8_t *)src;

	while(n){
		sum = (uint8_t)(sum + *s);
		s++;
		n--;
	}

	return sum;
}

static void *findrsdp(const char *ptr, const char *end){
	RSDP *rsdp;
	XSDP *xsdp;
	uint8_t sum;

	while(ptr < end){
		rsdp = (RSDP *)ptr;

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

		ptr += 16;
	}

	return 0;
}

static void *mapsdt(const uint64_t paddr){
	uint64_t frame = paddr & (uint64_t)-PAGE;
	SDTHeader *vsdt = (SDTHeader *)(kbreak + (size_t)(paddr & (PAGE - 1)));

	while((size_t)vsdt + sizeof(SDTHeader) > kbreak){
		mapkbreak(frame, PRESENT);
		frame += PAGE;
	}

	while((size_t)vsdt + vsdt->size > kbreak){
		mapkbreak(frame, PRESENT);
		frame += PAGE;
	}

	return (void *)vsdt;
}

static void handlemadt(const SDTHeader *sdt){
	char *ptr;
	MADTHeader *madtheader = (MADTHeader *)sdt;
	MADTEntry *madtentry;
	MADTEntry0 *madtentry0;
	MADTEntry5 *madtentry5;

	if(memcmp(sdt->sig, "APIC", 4) != 0){
		return;
	}

	if(checksum(sdt, sdt->size) != 0){
		return;
	}

	ptr = (char *)madtheader + sizeof(MADTHeader);
	lapic = (uint32_t *)(size_t)madtheader->addr;

	while(ptr < (char *)sdt + sdt->size){
		madtentry = (MADTEntry *)ptr;

		switch(madtentry->type){
		case 0:
			madtentry0 = (MADTEntry0 *)madtentry;

			if(madtentry0->flags & 1){
				registerlapicid(madtentry0->lapicid);
				break;
			}

			if(madtentry0->flags & 2){
				registerlapicid(madtentry0->lapicid);
			}

			break;
		case 5:
			madtentry5 = (MADTEntry5 *)madtentry;
			lapic = (uint32_t *)(size_t)madtentry5->addroverride;
		}

		ptr += madtentry->size;
	}
}

static void handlesdts(uint64_t sdt){
	sdt = (uint64_t)mapsdt(sdt);
	handlemadt((void *)sdt);

	// Here we could handle other SDTs as well.
}

static void handlersdt(const SDTHeader *sdt){
	size_t n = (sdt->size - sizeof(SDTHeader)) / 4;
	uint32_t *sdts = (uint32_t *)((size_t)sdt + sizeof(SDTHeader));

	if(memcmp(sdt->sig, "RSDT", 4) != 0){
		panic("RSDT signature not valid");
	}

	if(checksum(sdt, sdt->size) != 0){
		panic("RSDT checksum not valid");
	}

	while(n){
		handlesdts(*sdts);
		sdts++;
		n--;
	}
}

static void handlexsdt(const SDTHeader *sdt){
	size_t n = (sdt->size - sizeof(SDTHeader)) / 8;
	uint64_t *sdts = (uint64_t *)((size_t)sdt + sizeof(SDTHeader));

	if(memcmp(sdt->sig, "XSDT", 4) != 0){
		panic("XSDT signature not valid");
	}

	if(checksum(sdt, sdt->size) != 0){
		panic("XSDT checksum not valid");
	}

	while(n){
		handlesdts(*sdts);
		sdts++;
		n--;
	}
}

void parseacpi(void){
	RSDP *rsdp;
	XSDP *xsdp;
	char *start = (char *)((size_t) *(uint16_t *)0x40E << 4);
	char *end = start + 0x400;
	size_t oldkbreak = kbreak;

	if(!(rsdp = findrsdp(start, end))){
		rsdp = findrsdp((void *)0xE0000, (void *)0x100000);
	}

	if(!rsdp){
		panic("RSDP/XSDP not found");
	}

	if(rsdp->revision < 2){
		handlersdt(mapsdt((uint64_t)rsdp->rsdt));
	}else{
		xsdp = (XSDP *)rsdp;
		handlexsdt(mapsdt(xsdp->xsdt));
	}

	while(oldkbreak < kbreak){
		kbreak -= PAGE;
		unmappage(kbreak);
	}
}
