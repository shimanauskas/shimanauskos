#include <stddef.h>
#include <stdint.h>

#include <console.h>

#include <arch/x86/paging.h>
#include <arch/x86/pmm.h>
#include <arch/x86/vmm.h>

void init_console(void){
	unsigned int i = 0;

	buffer = (void *)kbreak;

	while(i < width * height){
		map_kbreak(alloc_frame(), PAGE_PRESENT_RW);
		i += PAGE_SIZE;
	}
}
