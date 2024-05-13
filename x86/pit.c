#include <stddef.h>
#include <stdint.h>
#include <idle.h>
#include <io.h>
#include <kprintf.h>

#define DIVIDER 1193

static size_t pitticks;

void initpit(void){
	outb(0x43, 0x34);
	outb(0x40, (uint8_t)DIVIDER);
	outb(0x40, (uint8_t)(DIVIDER >> 8));
}

void intpit(void){
	if(pitticks){
		pitticks--;
	}
}

void pitsleep(size_t ms){
	pitticks = ms;

	while(pitticks){
		halt();
	}
}

void testpit(void){
	kprintf("Testing PIT... ");
	pitsleep(1);
	kprintf("OK\n");
}
