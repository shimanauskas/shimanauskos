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
uint16_t *toebda = (uint16_t *)0x40E;

static uint8_t checksum(const void *src, size_t n){
	uint8_t sum = 0;
	uint8_t *s = (uint8_t *)src;

	while(n){
		n--;
		sum = (uint8_t)(sum + s[n]);
	}

	return sum;
}

static void *scanrsdp(const void *start, const void *end){
	char *s = (char *)start;
	char *e = (char *)end;
	struct rsdp *rsdp;
	struct xsdp *xsdp;
	uint8_t sum;

	while(s < e){
		rsdp = (struct rsdp *)s;

		if(memcmp(rsdp->sig, "RSD PTR ", 8) == 0){
			sum = checksum(rsdp, sizeof(struct rsdp));

			if(rsdp->revision == 2){
				xsdp = (struct xsdp *)rsdp;
				sum = checksum(xsdp, sizeof(struct xsdp));
			}

			if(sum == 0){
				return rsdp;
			}
		}

		s += 16;
	}

	return 0;
}

static void *mapsdt(const struct sdth *h){
	size_t vaddr = kbreak + ((size_t)h & (PAGE - 1));
	size_t paddr = (size_t)h & ~((size_t)PAGE - 1);

	while(vaddr + sizeof(struct sdth) > kbreak){
		mappage(kbreak, paddr, PRESENT);
		kbreak += PAGE;
		paddr += PAGE;
	}

	h = (struct sdth *)vaddr;

	while(vaddr + h->size > kbreak){
		mappage(kbreak, paddr, PRESENT);
		kbreak += PAGE;
		paddr += PAGE;
	}

	return (struct sdth *)vaddr;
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

static void handlemadt(const struct sdth *h){
	uint8_t *ptr;
	struct madth *madth = (struct madth *)h;
	struct madtentry *madtentry;
	struct madtentry0 *madtentry0;
	struct madtentry5 *madtentry5;

	if(memcmp(h->sig, "APIC", 4) == 0 && checksum(h, h->size) == 0){
		maplapic((size_t)madth->addr);
		ptr = (uint8_t *)(madth + 1);

		while(ptr < (uint8_t *)h + h->size){
			madtentry = (struct madtentry *)ptr;

			switch(madtentry->type){
			case 0:
				madtentry0 = (struct madtentry0 *)madtentry;
				handlelapic(madtentry0);
				break;
			case 5:
				madtentry5 = (struct madtentry5 *)madtentry;
				maplapic((size_t)madtentry5->addroverride);
			}

			ptr += madtentry->size;
		}
	}
}

static void handlersdt(const struct sdth *h){
	size_t i;
	uint32_t *sdt;

	if(memcmp(h->sig, "RSDT", 4) == 0 && checksum(h, h->size) == 0){
		i = (h->size - sizeof(struct sdth)) / 4;
		sdt = (uint32_t *)(h + 1);

		while(i--){
			handlemadt(mapsdt((void *)(size_t)sdt[i]));
		}
	}else{
		kprintf("RSDT not valid, can not continue\n");
		hang();
	}
}

static void handlexsdt(const struct sdth *h){
	size_t i;
	size_t *sdt;

	if(memcmp(h->sig, "XSDT", 4) == 0 && checksum(h, h->size) == 0){
		i = (h->size - sizeof(struct sdth)) / 8;
		sdt = (size_t *)(h + 1);

		while(i--){
			handlemadt(mapsdt((void *)(size_t)sdt[i]));
		}
	}else{
		kprintf("XSDT not valid, can not continue\n");
		hang();
	}
}

void parseacpi(void){
	struct rsdp *rsdp;
	struct xsdp *xsdp;

	char *start = (char *)((size_t)*toebda << 4);
	char *end = start + 0x400;

	if(!(rsdp = scanrsdp(start, end))){
		rsdp = scanrsdp((void *)0xE0000, (void *)0x100000);
	}

	if(rsdp){
		if(rsdp->revision == 0){
			handlersdt(mapsdt((void *)(size_t)rsdp->rsdt));
		}

		if(rsdp->revision == 2){
			xsdp = (struct xsdp *)rsdp;
			handlexsdt(mapsdt((void *)(size_t)xsdp->xsdt));
		}
	}else{
		kprintf("RSDP/XSDP not found, can not continue\n");
		hang();
	}
}
