#include <stddef.h>
#include <stdint.h>

#include <asm.h>
#include <panic.h>
#include <pit.h>
#include <portio.h>

#define FREQ 1193182

#define CMDPORT 0x43
#define DATAPORT 0x40

#define MODE 0 // 16-bit binary mode, interrupt on terminal count.
#define ACCESS (3 << 4) // Low-byte, high-byte.
#define CHANNEL (0 << 6)

static char tick;

void isrpit(void){
	tick = 1;
}

void pitsleep(const size_t us){
	uint64_t count = (uint64_t)FREQ * us / 1000000;

	if(count & 0xFFFFFFFFFFFF0000){
		panic("PIT sleep duration too long");
	}

	interruptsoff();

	tick = 0;

	outb(CMDPORT, MODE | ACCESS | CHANNEL);
	outb(DATAPORT, (uint8_t)count);
	outb(DATAPORT, (uint8_t)(count >> 8));

	interruptson();

	while(!tick){
		spinhint();
	}
}
