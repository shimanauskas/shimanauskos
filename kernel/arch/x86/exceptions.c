#include <stddef.h>
#include <stdint.h>

#include <cons.h>

void exception_no_error_code(unsigned int n);
void exception_error_code(unsigned int n, size_t error_code);
void exception_page_fault(size_t error_code, size_t addr);

void exception_no_error_code(unsigned int n){
	kprintf("Exception %X\n", n);
}

void exception_error_code(unsigned int n, size_t error_code){
	kprintf("Exception %X\nError code %X\n", n, error_code);
}

void exception_page_fault(size_t error_code, size_t addr){
	kprintf("Page fault\nError code %X\nAddress %X\n", error_code, addr);
}
