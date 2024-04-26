#include <stdint.h>
#include "hang.h"
#include "kprintf.h"

void excdiverr(void){
	kprintf("Exception: division error\n");
	hang();
}

void excpagefault(uint64_t error){
	kprintf("Exception: page fault, error code: %X\n", error);
	hang();
}

void excdefault(void){
	kprintf("Unhandled exception!\n");
	hang();
}

void intdefault(void){
	kprintf("Unhandled interrupt!\n");
}
