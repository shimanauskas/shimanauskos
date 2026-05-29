#include <stddef.h>
#include <stdint.h>

#include <asm.h>
#include <kprintf.h>
#include <panic.h>

void panic(const char *msg){
	interruptsoff();
	kprintf("Panic: %s", msg);
	hang();
}
