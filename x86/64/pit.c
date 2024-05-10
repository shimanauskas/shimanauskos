#include <stdint.h>
#include "cpu.h"
#include "kprintf.h"

uint64_t pitticks;

void intpit(void){
	pitticks++;
}

void testpit(void){
	uint64_t tmp = pitticks;

	kprintf("Testing PIT... ");

	while(tmp == pitticks){
		halt();
	}

	kprintf("OK\n");
}
