#include <stddef.h>
#include <stdint.h>
#include <kprintf.h>
#include <string.h>

struct rsdp{
	char sig[8];
	uint8_t sum;
	char oemid[6];
	uint8_t revision;
	uint32_t rsdtaddr;
};

struct xsdp{
	struct rsdp rsdp;
	uint32_t size;
	uint64_t xsdtaddr;
	uint8_t extsum;
	uint8_t reserved[3];
};

static uint8_t checksum(const void *src, size_t n){
	size_t i = 0;
	uint8_t sum = 0;
	uint8_t *s = (uint8_t *)src;

	while(i < n){
		sum += s[i];
		i++;
	}

	return sum;
}

static void *scanrsdp(void *start, void *end){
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

void printacpi(void){
	struct rsdp *rsdp = findrsdp();

	if(rsdp){
		kprintf("RSDP address: %X\n", rsdp);
		kprintf("ACPI revision: %u\n", rsdp->revision);

		return;
	}

	kprintf("RSDP not found\n");
}
