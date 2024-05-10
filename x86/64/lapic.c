#include <stdint.h>
#include "cpu.h"
#include "kprintf.h"
#include "lapic.h"
#include "mm.h"

extern uint64_t kbreak;

uint32_t *lapic;
uint64_t lapicticks;

void initlapic(void){
	lapic = (uint32_t *)mappage(kbreak, 0xFEE00000, RW | PRESENT);
	lapic[TIMERVECTOR] = 0x30;
	lapic[TIMERCOUNT] = 0x1000;
	kbreak += PAGE;
}

void intlapictimer(void){
	lapicticks++;
	lapic[TIMERCOUNT] = 0x1000;
	lapic[EOI] = 0;
}

void testlapictimer(void){
	uint64_t tmp = lapicticks;

	kprintf("Testing local APIC timer... ");

	while(tmp == lapicticks){
		halt();
	}

	kprintf("OK\n");
}
