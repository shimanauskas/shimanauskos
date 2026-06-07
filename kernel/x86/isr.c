#include <stddef.h>

#include <isr.h>
#include <kprintf.h>

void isr_common(size_t n){
	kprintf("Interrupt %X\n", n);
}

void isr_error_code(size_t n, size_t error_code){
	kprintf("Interrupt %X\nError code %X\n", n, error_code);
}

void isr_page_fault(size_t error_code, size_t addr){
	kprintf("Page fault\nError code %X\nAddress %X\n", error_code, addr);
}

void isr_spurious(size_t n){
	kprintf("Spurious interrupt %X\n", n);
}
