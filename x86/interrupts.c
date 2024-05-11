#include <stddef.h>
#include "idle.h"
#include "kprintf.h"

void excdiverr(void){
	kprintf("Exception: division error\n");
	hang();
}

void excpagefault(size_t error){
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
