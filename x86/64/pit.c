#include <stddef.h>
#include "cpu.h"
#include "kprintf.h"

size_t pitticks;

void intpit(void){
	pitticks++;
}

void testpit(void){
	size_t tmp = pitticks;

	kprintf("Testing PIT... ");

	while(tmp == pitticks){
		halt();
	}

	kprintf("OK\n");
}
