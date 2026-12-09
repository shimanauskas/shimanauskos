#include <stddef.h>
#include <stdint.h>

#include <asm.h>
#include <panic.h>
#include <timer.h>

#include <arch/x86/port_io.h>

#include <platform/pc/pit.h>

#define PIT_FREQ 1193182

#define PIT_CMD_PORT 0x43
#define PIT_DATA_PORT 0x40

#define PIT_ACCESS_MODE (3 << 4)

volatile char pit_tick;

static void set_pit(const size_t useconds){
	const uint64_t count = (uint64_t)PIT_FREQ * useconds / 1000000;

	if(count == 0){
		panic("PIT duration 0 may represent 65536");
	}

	if(count > 0xFFFF){
		panic("PIT duration too long");
	}

	interrupts_off();

	pit_tick = 0;
	outb(PIT_CMD_PORT, PIT_ACCESS_MODE);
	outb(PIT_DATA_PORT, (uint8_t)count);
	outb(PIT_DATA_PORT, (uint8_t)(count >> 8));

	interrupts_on();
}

static void pit_wait(void){
	while(!pit_tick){
		spin_hint();
	}
}

void init_pit(void){
	// Set the PIT to interrupt-on-terminal-count mode and let it fire (if
	// the PIT exists) in order to avoid unnecessary/unintentional periodic
	// interrupts afterwards.

	set_pit(1);

	set_timer = &set_pit;
	wait = &pit_wait;
}
