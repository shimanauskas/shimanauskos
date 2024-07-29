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

struct acpisdtheader{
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

extern uint64_t kbreak;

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
	uint8_t sum = 0xFF;

	while(s < e){
		rsdp = (struct rsdp *)s;

		if(memcmp(rsdp->sig, "RSD PTR ", 8) == 0){
			sum = checksum(rsdp, sizeof(struct rsdp));

			if(rsdp->revision == 2){
				sum += checksum(rsdp, sizeof(struct xsdp));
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

static struct acpisdtheader *mapsdt(void *sdt){
	uint64_t vaddr, paddr;
	struct acpisdtheader *h;

	vaddr = kbreak + ((uint64_t)sdt & (PAGE - 1));
	paddr = (uint64_t)sdt & ~(PAGE - 1);

	while(vaddr + sizeof(struct acpisdtheader) > kbreak){
		mappage(kbreak, paddr, RW | PRESENT);
		kbreak += PAGE;
		paddr += PAGE;
	}

	h = (struct acpisdtheader *)vaddr;

	while(vaddr + h->size > kbreak){
		mappage(kbreak, paddr, RW | PRESENT);
		kbreak += PAGE;
		paddr += PAGE;
	}

	return (struct acpisdtheader *)vaddr;
}

void printacpi(void){
	struct rsdp *rsdp = findrsdp();
	struct xsdp *xsdp;
	struct acpisdtheader *h;

	if(rsdp){
		kprintf("RSDP found\n");

		if(rsdp->revision == 0){
			h = mapsdt((void *)(uint64_t)rsdp->rsdt);

			if(checksum(h, h->size) == 0){
				kprintf("RSDT found\n");
			}
		}

		if(rsdp->revision == 2){
			xsdp = (struct xsdp *)rsdp;
			h = mapsdt((void *)xsdp->xsdt);

			if(checksum(h, h->size) == 0){
				kprintf("XSDT found\n");
			}
		}

		return;
	}

	kprintf("RSDP not found\n");
}
