#include <stddef.h>

#include <isr.h>
#include <kprintf.h>

void isrcommon(size_t n){
	kprintf("Interrupt %X\n", n);
}

void isrerrorcode(size_t n, size_t errorcode){
	kprintf("Interrupt %X\nError code %X\n", n, errorcode);
}

void isrpagefault(size_t errorcode, size_t addr){
	kprintf("Page fault\nError code %X\nAddress %X\n", errorcode, addr);
}

void isrspurious(size_t n){
	kprintf("Spurious interrupt %X\n", n);
}
