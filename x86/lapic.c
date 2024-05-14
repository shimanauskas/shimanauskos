#include <stddef.h>
#include <stdint.h>
#include <idle.h>
#include <kprintf.h>
#include <lapic.h>
#include <mm.h>

#define TIMERVECTOR (0x320 / 4)
#define TIMERCOUNT (0x380 / 4)
#define EOI (0xB0 / 4)

extern size_t kbreak;
static uint32_t *lapic;
static size_t lapicticks;

void initlapic(void){
	lapic = mappage(kbreak, 0xFEE00000, RW | PRESENT);
	lapic[TIMERVECTOR] = 0x30;
	lapic[TIMERCOUNT] = 0x1000;
	kbreak += PAGE;
}

void irqlapictimer(void){
	lapicticks++;
	lapic[TIMERCOUNT] = 0x1000;
	lapic[EOI] = 0;
}

void testlapictimer(void){
	size_t tmp = lapicticks;

	kprintf("Testing local APIC timer... ");

	while(tmp == lapicticks){
		halt();
	}

	kprintf("OK\n");
}
