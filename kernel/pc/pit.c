#include <stddef.h>
#include <stdint.h>

#include <asm.h>
#include <panic.h>
#include <pit.h>
#include <portio.h>
#include <timer.h>

#define FREQ 1193182

#define PIT_CMD_PORT 0x43
#define PIT_DATA_PORT 0x40

#define MODE 0 // 16-bit binary mode, interrupt on terminal count.
#define ACCESS (3 << 4) // Low-byte, high-byte.
#define CHANNEL (0 << 6)

static char tick;

static void set_pit(const size_t us){
	uint64_t count = (uint64_t)FREQ * us / 1000000;

	if(count & (uint64_t)-0x10000){
		panic("PIT duration too long");
	}

	interrupts_off();

	tick = 0;

	outb(PIT_CMD_PORT, MODE | ACCESS | CHANNEL);
	outb(PIT_DATA_PORT, (uint8_t)count);
	outb(PIT_DATA_PORT, (uint8_t)(count >> 8));

	interrupts_on();
}

static void pit_wait(void){
	while(!tick){
		spin_hint();
	}
}

void irq_pit(void){
	tick = 1;
}

void init_pit(void){
	set_timer = &set_pit;
	wait = &pit_wait;
	sleep(1);
}
