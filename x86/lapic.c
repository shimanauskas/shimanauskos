#include <stddef.h>
#include <stdint.h>
#include <asm.h>
#include <kprintf.h>
#include <lapic.h>
#include <mm.h>
#include <pit.h>
#include <string.h>

#define EOI (0xB0 / 4)
#define SPURIOUS (0xF0 / 4)
#define CMDLO (0x300 / 4)
#define CMDHI (0x310 / 4)
#define TIMER (0x320 / 4)
#define INITCOUNT (0x380 / 4)
#define CURRCOUNT (0x390 / 4)

extern size_t kbreak;
static uint8_t lapicticks[256];
static size_t ticksper1us;
uint8_t lapicids[256];
volatile uint32_t *lapic;
int lapics;

static int findid(void){
	int i = 0;

	while(lapicids[i] != currlapicid()){
		i++;
	}

	return i;
}

void maplapics(void){
	lapic = (uint32_t *)mappage(kbreak, (size_t)lapic, RW | PRESENT);
	kbreak += PAGE;
}

void initlapic(void){
	lapic[SPURIOUS] = 0x10F;
	lapic[TIMER] = 0x30;
}

void calibratelapic(void){
	lapic[INITCOUNT] = 0xFFFFFFFF;
	pitsleep(1);
	ticksper1us = (0xFFFFFFFF - lapic[CURRCOUNT]) / 1000;
}

void registerlapic(uint8_t lapicid){
	lapicids[lapics] = lapicid;
	lapics++;
}

void initcores(void){
	size_t trampolinesize = (size_t)&trampolineend - (size_t)&trampoline;
	int i, j;

	memcpy((void *)0x8000, (void *)(size_t)&trampoline, trampolinesize);
	bumpkbreak((size_t)(PAGE * (lapics + 1)));
	i = 0;

	while(i < lapics){
		if(lapicids[i] != currlapicid()){
			lapic[CMDHI] = (uint32_t)(lapicids[i] << 24);
			lapic[CMDLO] = 0xC500;
			lapic[CMDHI] = (uint32_t)(lapicids[i] << 24);
			lapic[CMDLO] = 0x8500;
			lapicsleep(10000);
			j = 0;

			while(j < 2) {
				lapic[CMDHI] = (uint32_t)(lapicids[i] << 24);
				lapic[CMDLO] = 0x608;
				lapicsleep(200);
				j++;
			}
		}

		i++;
	}
}

void irqlapictimer(void){
	if(lapicticks[findid()]){
		lapicticks[findid()] = 0;
	}

	lapic[EOI] = 0;
}

void lapicsleep(size_t us){
	lapicticks[findid()] = 1;
	lapic[INITCOUNT] = (uint32_t)(us * ticksper1us);

	while(lapicticks[findid()]){
		halt();
	}
}

void testlapictimer(void){
	kprintf("Testing local APIC timer... ");
	lapicsleep(1);
	kprintf("OK\n");
}

void listlapics(void){
	int i = 0;

	kprintf("LAPIC: %X\n", lapic);

	while(i < lapics){
		kprintf("ID: %u\n", lapicids[i]);
		i++;
	}
}
