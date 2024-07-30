#include <stddef.h>
#include <stdint.h>
#include <kprintf.h>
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
	uint8_t extsum;
	uint8_t reserved[3];
};

struct sdthead{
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
	char *start = (char *)((size_t) *(uint16_t *)0x40E << 4);
	char *end = start + 0x400;

	if((rsdp = scanrsdp(start, end))){
		return rsdp;
	}

	if((rsdp = scanrsdp((void *)0xE0000, (void *)0x100000))){
		return rsdp;
	}

	return 0;
}

static struct sdthead *mapsdt(const struct sdthead *h){
	size_t vaddr = kbreak + ((size_t)h & (PAGE - 1));
	size_t paddr = (size_t)h & ~(PAGE - 1);

	while(vaddr + sizeof(struct sdthead) > kbreak){
		mappage(kbreak, paddr, PRESENT);
		kbreak += PAGE;
		paddr += PAGE;
	}

	h = (struct sdthead *)vaddr;

	while(vaddr + h->size > kbreak){
		mappage(kbreak, paddr, PRESENT);
		kbreak += PAGE;
		paddr += PAGE;
	}

	return (struct sdthead *)vaddr;
}

static void handlemadt(const struct sdthead *h){
	uint32_t lapic;
	uint8_t *ptr;

	if(memcmp(h, "APIC", 4) == 0 && checksum(h, h->size) == 0){
		kprintf("MADT found\n");
		lapic = *(uint32_t *)((char *)h + sizeof(struct sdthead));
		kprintf("Local APIC address: %X\n", lapic);
		ptr = (uint8_t *)h + sizeof(struct sdthead) + 8;

		while(ptr < (uint8_t *)h + h->size){
			if(*ptr == 0){
				kprintf("Local APIC ID: %u\n", *(ptr + 3));
			}

			ptr += *(ptr + 1);
		}
	}
}

void printacpi(void){
	struct rsdp *rsdp = findrsdp();
	struct xsdp *xsdp;
	struct sdthead *h;
	size_t i;
	char *tmp;
	uint32_t *ptr32;
	size_t *ptr64;

	if(rsdp){
		kprintf("RSDP found\n");

		if(rsdp->revision == 0){
			h = mapsdt((void *)(size_t)rsdp->rsdt);

			if(checksum(h, h->size) == 0){
				kprintf("RSDT found\n");
				i = (h->size - sizeof(struct sdthead)) / 4;
				tmp = (char *)h + sizeof(struct sdthead);
				ptr32 = (uint32_t *)tmp;

				while(i--){
					h = mapsdt((void *)(size_t)ptr32[i]);
					handlemadt(h);
				}
			}
		}

		if(rsdp->revision == 2){
			xsdp = (struct xsdp *)rsdp;
			h = mapsdt((void *)(size_t)xsdp->xsdt);

			if(checksum(h, h->size) == 0){
				kprintf("XSDT found\n");
				i = (h->size - sizeof(struct sdthead)) / 8;
				tmp = (char *)h + sizeof(struct sdthead);
				ptr64 = (size_t *)tmp;

				while(i--){
					h = mapsdt((void *)(size_t)ptr64[i]);
					handlemadt(h);
				}
			}
		}

		return;
	}

	kprintf("RSDP not found\n");
}
