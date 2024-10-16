#include <stddef.h>
#include <stdint.h>
#include <asm.h>
#include <kprintf.h>
#include <lapic.h>
#include <mm.h>
#include <pit.h>

#define VECTOR (0x320 / 4)
#define INITCOUNT (0x380 / 4)
#define CURRCOUNT (0x390 / 4)
#define EOI (0xB0 / 4)

extern size_t kbreak;
static uint32_t *lapic;
static size_t lapicticks, ticksper1ms;

void initlapic(void){
	lapic = mappage(kbreak, 0xFEE00000, RW | PRESENT);
	kbreak += PAGE;
	lapic[VECTOR] = 0x30;
	lapic[INITCOUNT] = 0xFFFFFFFF;
	pitsleep(1);
	ticksper1ms = 0xFFFFFFFF - lapic[CURRCOUNT];
}

void irqlapictimer(void){
	if(lapicticks){
		lapicticks = 0;
	}

	lapic[EOI] = 0;
}

void lapicsleep(size_t ms){
	lapic[INITCOUNT] = ms * ticksper1ms;
	lapicticks = 1;

	while(lapicticks){
		halt();
	}
}

void testlapictimer(void){
	kprintf("Testing local APIC timer... ");
	lapicsleep(1);
	kprintf("OK\n");
}
