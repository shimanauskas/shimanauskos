#include <stddef.h>
#include <stdint.h>
#include <asm.h>
#include <kprintf.h>
#include <pit.h>

#define FREQ 1193182

static size_t pitticks;

void irqpit(void){
	pitticks = 0;
}

void pitsleep(size_t ms){
	uint64_t count = FREQ * (uint64_t)ms / 1000;

	pitticks = 1;
	outb(0x43, 0x30);
	outb(0x40, (uint8_t)count);
	outb(0x40, (uint8_t)(count >> 8));

	while(pitticks){
		pause();
	}
}

void testpit(void){
	kprintf("Testing PIT... ");
	pitsleep(1);
	kprintf("OK\n");
}
