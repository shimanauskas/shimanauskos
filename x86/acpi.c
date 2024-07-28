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

uint8_t rsdpsum(const void *rsdp){
	size_t i = 0;
	uint8_t sum = 0;
	uint8_t *ptr = (uint8_t *)rsdp;

	while(i < sizeof(struct rsdp)){
		sum += ptr[i];
		i++;
	}

	return sum;
}

void findrsdp(void){
	char *ptr = (char *)((size_t) *(uint16_t *)0x40E << 4);
	char *ptrlimit = ptr + 0x400;
	struct rsdp *rsdp;

	while(ptr < ptrlimit){
		rsdp = (struct rsdp *)ptr;

		if(memcmp(rsdp->sig, "RSD PTR ", 8) == 0){
			if(rsdpsum(rsdp) == 0){
				kprintf("RSDP address: %X\n", rsdp);
				kprintf("ACPI revision: %u\n", rsdp->revision);

				return;
			}
		}

		ptr += 16;
	}

	ptr = (char *)0xE0000;

	while(ptr < (char *)0x100000){
		rsdp = (struct rsdp *)ptr;

		if(memcmp(rsdp->sig, "RSD PTR ", 8) == 0){
			if(rsdpsum(rsdp) == 0){
				kprintf("RSDP address: %X\n", rsdp);
				kprintf("ACPI revision: %u\n", rsdp->revision);

				return;
			}
		}

		ptr += 16;
	}

	kprintf("RSDP not found\n");
}
