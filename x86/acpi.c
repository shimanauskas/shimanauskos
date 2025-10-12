#include <stddef.h>
#include <stdint.h>
#include <acpi.h>
#include <asm.h>
#include <kprintf.h>
#include <lapic.h>
#include <mm.h>
#include <string.h>

struct rsdp{
	char sig[8];
	uint8_t sum;
	char oemid[6];
	uint8_t revision;
	uint32_t rsdt;
};

struct xsdp{
	struct rsdp rsdp;
	uint32_t size;
	uint64_t xsdt;
	uint8_t sum;
	uint8_t reserved[3];
};

struct sdth{
	char sig[4];
	uint32_t size;
	uint8_t revision;
	uint8_t sum;
	char oemid[6];
	char oemtableid[8];
	uint32_t oemrevision;
	uint32_t creatorid;
	uint32_t creatorrevision;
};

struct madth{
	struct sdth h;
	uint32_t addr;
	uint32_t flags;
};

struct madtentry{
	uint8_t type;
	uint8_t size;
};

struct madtentry0{
	struct madtentry h;
	uint8_t processorid;
	uint8_t lapicid;
	uint32_t flags;
};

struct madtentry5{
	struct madtentry h;
	uint16_t reserved;
	uint64_t addroverride;
};

extern size_t kbreak;

static uint8_t checksum(const void *src, size_t n){
	uint8_t sum = 0;
	uint8_t *s = (uint8_t *)src;

	while(n){
		sum = (uint8_t)(sum + *s++);
		n--;
	}

	return sum;
}

static void *scanrsdp(const char *ptr, const char *end){
	struct rsdp *rsdp;
	struct xsdp *xsdp;
	uint8_t sum;

	while(ptr < end){
		rsdp = (struct rsdp *)ptr;

		if(memcmp(rsdp->sig, "RSD PTR ", 8) == 0){
			sum = checksum(rsdp, sizeof(struct rsdp));

			if(rsdp->revision >= 2){
				xsdp = (struct xsdp *)rsdp;
				sum = checksum(xsdp, sizeof(struct xsdp));
			}

			if(sum == 0){
				return rsdp;
			}
		}

		ptr += 16;
	}

	return 0;
}

static void *mapsdt(const struct sdth *sdt){
	size_t vaddr = kbreak + ((size_t)sdt & (PAGE - 1));
	size_t paddr = (size_t)sdt & (size_t)-PAGE;

	while(vaddr + sizeof(struct sdth) > kbreak){
		mappage(kbreak, paddr, PRESENT);
		kbreak += PAGE;
		paddr += PAGE;
	}

	sdt = (struct sdth *)vaddr;

	while(vaddr + sdt->size > kbreak){
		mappage(kbreak, paddr, PRESENT);
		kbreak += PAGE;
		paddr += PAGE;
	}

	return (struct sdth *)vaddr;
}

static void unmapsdt(size_t oldkbreak){
	while(oldkbreak < kbreak){
		kbreak -= PAGE;
		unmappage(kbreak);
	}
}

static void handlelapic(struct madtentry0 *madtentry0){
	if(madtentry0->flags & 1){
		registerlapicid(madtentry0->lapicid);
	}else{
		if(madtentry0->flags & 2){
			registerlapicid(madtentry0->lapicid);
		}
	}
}

static void handlemadt(const struct sdth *sdt){
	char *ptr;
	struct madth *madth = (struct madth *)sdt;
	struct madtentry *madtentry;
	struct madtentry0 *madtentry0;
	struct madtentry5 *madtentry5;

	if((memcmp(sdt->sig, "APIC", 4) | checksum(sdt, sdt->size)) == 0){
		setlapic((size_t)madth->addr);
		ptr = (char *)madth + sizeof(struct madth);

		while(ptr < (char *)sdt + sdt->size){
			madtentry = (struct madtentry *)ptr;

			switch(madtentry->type){
			case 0:
				madtentry0 = (struct madtentry0 *)madtentry;
				handlelapic(madtentry0);
				break;
			case 5:
				madtentry5 = (struct madtentry5 *)madtentry;
				setlapic((size_t)madtentry5->addroverride);
			}

			ptr += madtentry->size;
		}
	}
}

static void handlersdt(const struct sdth *sdt){
	size_t n, oldkbreak;
	uint32_t *indirectsdt;

	if((memcmp(sdt->sig, "RSDT", 4) | checksum(sdt, sdt->size)) == 0){
		n = (sdt->size - sizeof(struct sdth)) / 4;
		indirectsdt = (uint32_t *)((size_t)sdt + sizeof(struct sdth));

		while(n){
			oldkbreak = kbreak;
			handlemadt(mapsdt((void *)(size_t)*indirectsdt++));
			unmapsdt(oldkbreak);
			n--;
		}
	}else{
		interruptsoff();
		kprintf("RSDT not valid, can not continue\n");
		hang();
	}
}

static void handlexsdt(const struct sdth *sdt){
	size_t n, oldkbreak;
	uint64_t *indirectsdt;

	if((memcmp(sdt->sig, "XSDT", 4) | checksum(sdt, sdt->size)) == 0){
		n = (sdt->size - sizeof(struct sdth)) / 8;
		indirectsdt = (uint64_t *)((size_t)sdt + sizeof(struct sdth));

		while(n){
			oldkbreak = kbreak;
			handlemadt(mapsdt((void *)(size_t)*indirectsdt++));
			unmapsdt(oldkbreak);
			n--;
		}
	}else{
		interruptsoff();
		kprintf("XSDT not valid, can not continue\n");
		hang();
	}
}

void parseacpi(void){
	struct rsdp *rsdp;
	struct xsdp *xsdp;

	char *start = (char *)((size_t) *(uint16_t *)0x40E << 4);
	char *end = start + 0x400;
	size_t oldkbreak;

	if(!(rsdp = scanrsdp(start, end))){
		rsdp = scanrsdp((char *)0xE0000, (char *)0x100000);
	}

	if(rsdp){
		oldkbreak = kbreak;

		if(rsdp->revision < 2){
			handlersdt(mapsdt((void *)(size_t)rsdp->rsdt));
		}else{
			xsdp = (struct xsdp *)rsdp;
			handlexsdt(mapsdt((void *)(size_t)xsdp->xsdt));
		}

		unmapsdt(oldkbreak);
	}else{
		interruptsoff();
		kprintf("RSDP/XSDP not found, can not continue\n");
		hang();
	}
}
