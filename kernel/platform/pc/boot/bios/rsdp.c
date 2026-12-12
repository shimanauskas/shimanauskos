#include <stddef.h>
#include <stdint.h>

#include <checksum.h>

#include <platform/pc/acpi/acpi.h>
#include <platform/pc/boot.h>

#define SIG_RSD_PTR_ 0x2052545020445352

void *find_rsdp(void){
	const RSDP *rsdp;
	const XSDP *xsdp;
	size_t addr = 0x80000;
	uint8_t sum;

	while(addr < 0x100000){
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
				return (void *)rsdp;
			}
		}

		addr += 16;
	}

	return 0;
}
