#include <stddef.h>
#include <stdint.h>

#include <asm.h>
#include <kprintf.h>
#include <panic.h>

void panic(const char *str){
	interruptsoff();
	kprintf("Panic: %s\n", str);
	hang();
}
