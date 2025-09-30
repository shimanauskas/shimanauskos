#include <stddef.h>
#include <stdint.h>
#include <asm.h>
#include <kprintf.h>
#include <pit.h>

#define FREQ 1193182

static size_t tick;

void isrpit(void){
	tick = 0;
}

void pitsleep(const size_t ms){
	uint64_t count = FREQ * (uint64_t)ms / 1000;

	tick = 1;
	outb(0x43, 0x30);
	outb(0x40, (uint8_t)count);
	outb(0x40, (uint8_t)(count >> 8));

	while(tick){
		pause();
	}
}

void testpit(void){
	kprintf("Testing PIT... ");
	pitsleep(1);
	kprintf("OK\n");
}
