#include <stddef.h>
#include <stdint.h>

#include <asm.h>
#include <kprintf.h>
#include <panic.h>

void panic(const char *msg){
	interrupts_off();
	kprintf("Panic: %s\n", msg);
	hang();
}
