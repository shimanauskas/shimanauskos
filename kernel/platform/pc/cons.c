#include <stddef.h>
#include <stdint.h>

#include <cons.h>

#include <arch/x86/paging.h>
#include <arch/x86/pmm.h>
#include <arch/x86/vmm.h>

void init_cons(void){
	unsigned int i = 0;

	cons.buffer = (void *)kbreak;

	while(i < cons.width * cons.height){
		map_kbreak(alloc_frame(), PAGE_PRESENT_RW);
		i += PAGE_SIZE;
	}
}
