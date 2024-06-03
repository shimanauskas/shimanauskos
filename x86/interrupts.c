#include <stddef.h>
#include <kprintf.h>

void excdiverr(void){
	kprintf("Exception: division error\n");
}

void excpagefault(size_t error){
	kprintf("Exception: page fault, error code: %X\n", error);
}

void excdefault(void){
	kprintf("Unhandled exception!\n");
}

void irqdefault(void){
	kprintf("Unhandled interrupt request!\n");
}

void irqataprimary(void){
	kprintf("Primary ATA hard disk interrupt request!\n");
}

void irqatasecondary(void){
	kprintf("Secondary ATA hard disk interrupt request!\n");
}
