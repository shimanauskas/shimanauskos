#include <stddef.h>

#include <irq.h>
#include <kprintf.h>

void irq_common(size_t n){
	kprintf("IRQ %X\n", n);
}

void irq_spurious(size_t n){
	kprintf("Spurious IRQ %X\n", n);
}
