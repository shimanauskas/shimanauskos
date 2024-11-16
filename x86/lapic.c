#include <stddef.h>
#include <stdint.h>
#include <asm.h>
#include <kprintf.h>
#include <lapic.h>
#include <mm.h>
#include <pit.h>
#include <string.h>

#define CMDLO (0x300 / 4)
#define CMDHI (0x310 / 4)
#define VECTOR (0x320 / 4)
#define INITCOUNT (0x380 / 4)
#define CURRCOUNT (0x390 / 4)
#define EOI (0xB0 / 4)
#define SPURIOUS (0xF0 / 4)

extern size_t kbreak;
static volatile uint32_t *lapic;
static uint8_t lapics = 1;
static uint8_t lapicids[256];
static uint8_t lapicticks[256];
static size_t ticksper1ms;

void maplapicvectors(){
	lapic[SPURIOUS] = 0x10F;
	lapic[VECTOR] = 0x30;
}

void initlapic(void){
	lapic = mappage(kbreak, 0xFEE00000, RW | PRESENT);
	kbreak += PAGE;
	maplapicvectors();
	lapic[INITCOUNT] = 0xFFFFFFFF;
	pitsleep(1);
	ticksper1ms = 0xFFFFFFFF - lapic[CURRCOUNT];
}

void initlapictable(void){
	lapicids[0] = currlapicid();
}

void registerlapic(uint8_t lapicid){
	int i = 0;

	while(i < lapics && lapicids[i] != lapicid){
		i++;
	}

	if(i < lapics){
		return;
	}

	if(lapicids[i] != lapicid || lapicid != currlapicid()){
		lapicids[lapics++] = lapicid;
	}
}

void initcores(){
	int i, j;
	size_t trampolinesize = (size_t)&trampolineend - (size_t)&trampoline;

	memcpy((void *)0x8000, (void *)(size_t)&trampoline, trampolinesize);
	i = 0;

	while(i < lapics){
		if(lapicids[i] != currlapicid()){
			lapic[CMDHI] = i << 24;
			lapic[CMDLO] = 0xC500;
			lapic[CMDHI] = i << 24;
			lapic[CMDLO] = 0x8500;
			lapicsleep(10);
			j = 0;

			while(j < 2) {
				lapic[CMDHI] = i << 24;
				lapic[CMDLO] = 0x608;
				lapicsleep(1);
				j++;
			}
		}

		i++;
	}
}

void irqlapictimer(void){
	if(lapicticks[currlapicid()]){
		lapicticks[currlapicid()] = 0;
	}

	lapic[EOI] = 0;
}

void lapicsleep(size_t ms){
	lapic[INITCOUNT] = ms * ticksper1ms;
	lapicticks[currlapicid()] = 1;

	while(lapicticks[currlapicid()]){
		halt();
	}
}

void testlapictimer(void){
	kprintf("Testing local APIC timer... ");
	lapicsleep(1);
	kprintf("OK\n");
}
