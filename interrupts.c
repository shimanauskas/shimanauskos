#include <stdint.h>
#include "hang.h"
#include "vga.h"

void excdiverr(void){
	vgaprintf("Exception: division error\n");
	hang();
}

void excpagefault(uint64_t error){
	vgaprintf("Exception: page fault, error code: %X\n", error);
	hang();
}

void excdefault(void){
	vgaprintf("Unhandled exception!\n");
	hang();
}

void intdefault(void){
	vgaprintf("Unhandled interrupt!\n");
	hang();
}
