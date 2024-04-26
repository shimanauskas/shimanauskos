#include <stdint.h>
#include "cpu.h"
#include "kprintf.h"

volatile uint64_t ticks = 0;

void intpit(void){
	ticks++;
}

void testpit(void){
	uint64_t tmp = ticks;

	kprintf("Testing PIT... ");

	while(tmp == ticks){
		halt();
	}

	kprintf("OK\n");
}
