#include <stddef.h>
#include <stdint.h>
#include <align.h>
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

extern size_t kbreak;
extern int lapics;
uint16_t *toebda = (uint16_t *)0x40E;

static uint8_t checksum(const void *src, size_t n){
	uint8_t sum = 0;
	uint8_t *s = (uint8_t *)src;

	while(n){
		n--;
		sum += s[n];
	}

	return sum;
}

static void *scanrsdp(const void *start, const void *end){
	char *s = (char *)align((size_t)start, 16);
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
				sum += checksum(xsdp, sizeof(struct xsdp));
			}

			if(sum == 0){
				return rsdp;
			}
		}

		s += 16;
	}

	return 0;
}

static void *findrsdp(void){
	struct rsdp *rsdp;
	char *start = (char *)((size_t)*toebda << 4);
	char *end = start + 0x400;

	if((rsdp = scanrsdp(start, end))){
		return rsdp;
	}

	if((rsdp = scanrsdp((void *)0xE0000, (void *)0x100000))){
		return rsdp;
	}

	return 0;
}

static void *mapsdt(const struct sdth *h){
	size_t vaddr = kbreak + ((size_t)h & (PAGE - 1));
	size_t paddr = (size_t)h & ~(PAGE - 1);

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

static void handlelapic(size_t lapic, uint8_t *ptr){
	if((uint32_t) *(ptr + 4) & 1){
		registerlapic(lapic, *(ptr + 3));
	}else{
		if((uint32_t) *(ptr + 4) & 2){
			registerlapic(lapic, *(ptr + 3));
		}
	}
}

static void handlemadt(const struct sdth *h){
	size_t lapic;
	uint8_t *ptr;

	if(memcmp(h, "APIC", 4) == 0 && checksum(h, h->size) == 0){
		lapic = (size_t) *(uint32_t *)(h + 1);
		ptr = (uint8_t *)(h + 1) + 8;

		while(ptr < (uint8_t *)h + h->size){
			if(*ptr == 5){
				lapic = (size_t) *(ptr + 4);
			}

			if(*ptr == 0){
				handlelapic(lapic, ptr);
			}

			ptr += *(ptr + 1);
		}
	}
}

static void handlersdt(const struct sdth *h){
	size_t i;
	uint32_t *ptr;

	if(checksum(h, h->size) == 0){
		i = (h->size - sizeof(struct sdth)) / 4;
		ptr = (uint32_t *)(h + 1);

		while(i--){
			handlemadt(mapsdt((void *)(size_t)ptr[i]));
		}

		if(lapics == 0){
			kprintf("No local APICS found, can not continue\n");
			hang();
		}
	}else{
		kprintf("RSDT not valid, can not continue\n");
		hang();
	}
}

static void handlexsdt(const struct sdth *h){
	size_t i;
	size_t *ptr;

	if(checksum(h, h->size) == 0){
		i = (h->size - sizeof(struct sdth)) / 8;
		ptr = (size_t *)(h + 1);

		while(i--){
			handlemadt(mapsdt((void *)(size_t)ptr[i]));
		}

		if(lapics == 0){
			kprintf("No local APICS found, can not continue\n");
			hang();
		}
	}else{
		kprintf("XSDT not valid, can not continue\n");
		hang();
	}
}

void parseacpi(void){
	struct rsdp *rsdp = findrsdp();
	struct xsdp *xsdp;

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
