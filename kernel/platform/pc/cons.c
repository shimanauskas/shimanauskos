#include <stddef.h>
#include <stdint.h>

#include <cons.h>
#include <fb.h>

#include <arch/x86/paging.h>
#include <arch/x86/pmm.h>
#include <arch/x86/vmm.h>

void init_cons(void){
	uint32_t i = 0;

	cons.buf = (void *)kbreak;
	cons.width = fb.width / 8;
	cons.height = fb.height / 16;

	while(i < cons.width * cons.height){
		map_kbreak(alloc_frame(), PAGE_PRESENT_RW);
		i += PAGE_SIZE;
	}
}
