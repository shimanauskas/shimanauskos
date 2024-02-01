#include <stdint.h>
#include "cpu.h"
#include "vga.h"

volatile uint64_t ticks = 0;

void intpit(void){
	ticks++;
}

void testpit(void){
	uint64_t tmp = ticks;

	vgaprintf("Testing PIT... ");

	while(tmp == ticks){
		halt();
	}

	vgaprintf("OK\n");
}
