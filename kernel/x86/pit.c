#include <stddef.h>
#include <stdint.h>

#include <asm.h>
#include <panic.h>
#include <pit.h>
#include <portio.h>

#define FREQ 1193182

#define CMD_PORT 0x43
#define DATA_PORT 0x40

#define MODE 0 // 16-bit binary mode, interrupt on terminal count.
#define ACCESS (3 << 4) // Low-byte, high-byte.
#define CHANNEL (0 << 6)

static char tick;

void isr_pit(void){
	tick = 1;
}

void set_pit(const size_t us){
	uint64_t count = (uint64_t)FREQ * us / 1000000;

	if(count & (uint64_t)-0x10000){
		panic("PIT duration too long");
	}

	interrupts_off();

	tick = 0;

	outb(CMD_PORT, MODE | ACCESS | CHANNEL);
	outb(DATA_PORT, (uint8_t)count);
	outb(DATA_PORT, (uint8_t)(count >> 8));

	interrupts_on();
}

void pit_wait(void){
	while(!tick){
		spin_hint();
	}
}

void pit_sleep(const size_t us){
	set_pit(us);
	pit_wait();
}
