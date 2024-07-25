#include <stddef.h>
#include <stdint.h>
#include <kprintf.h>
#include <string.h>

void findrsdp(void){
	char *ptr = (char *)((size_t)*(uint16_t *)0x40E << 4);
	char *ptrlimit = ptr + 0x400;
	char sig[] = "RSD PTR ";

	while(ptr < ptrlimit){
		if(memcmp(ptr, sig, 8) == 0){
			kprintf("RSDP: %X\n", ptr);

			return;
		}

		ptr += 16;
	}

	ptr = (char *)0xE0000;

	while(ptr < (char *)0x100000){
		if(memcmp(ptr, sig, 8) == 0){
			kprintf("RSDP: %X\n", ptr);

			return;
		}

		ptr += 16;
	}

	kprintf("RSDP not found\n");
}
