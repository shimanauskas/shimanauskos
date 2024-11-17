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
static uint8_t lapics = 1;
static uint8_t lapicids[256];
static uint8_t lapicticks[256];
static size_t plapics[256];
static size_t vlapics[256];
static size_t ticksper1ms;

static uint8_t findid(void){
	uint8_t i = 0;

	while(lapicids[i] != currlapicid()){
		i++;
	}

	return i;
}

void maplapicvectors(){
	uint32_t *lapic;

	lapic = (uint32_t *)vlapics[findid()];
	lapic[SPURIOUS] = 0x10F;
	lapic[VECTOR] = 0x30;
}

void initlapic(void){
	uint32_t *lapic;

	maplapicvectors();
	lapic = (uint32_t *)vlapics[findid()];
	lapic[INITCOUNT] = 0xFFFFFFFF;
	pitsleep(1);
	ticksper1ms = 0xFFFFFFFF - lapic[CURRCOUNT];
}

void registerlapic(size_t lapic, uint8_t lapicid){
	int i = 0;

	while(i < lapics && lapicids[i] != lapicid){
		i++;
	}

	plapics[i] = lapic;
	vlapics[i] = (size_t)mappage(kbreak, lapic, RW | PRESENT);
	kbreak += PAGE;
	lapicids[i] = lapicid;

	if(i == lapics){
		lapics++;
	}
}

void initcores(){
	volatile uint32_t *lapic;
	int i, j;

	memcpy((void *)0x8000, (void *)(size_t)&trampoline, 0x9A);
	i = 0;
	lapic = (uint32_t *)vlapics[findid()];

	while(i < lapics){
		if(lapicids[i] != currlapicid()){
			lapic[CMDHI] = lapicids[i] << 24;
			lapic[CMDLO] = 0xC500;
			lapic[CMDHI] = lapicids[i] << 24;
			lapic[CMDLO] = 0x8500;
			lapicsleep(10);
			j = 0;

			while(j < 2) {
				lapic[CMDHI] = lapicids[i] << 24;
				lapic[CMDLO] = 0x608;
				lapicsleep(1);
				j++;
			}
		}

		i++;
	}
}

void irqlapictimer(void){
	uint32_t *lapic;

	if(lapicticks[findid()]){
		lapicticks[findid()] = 0;
	}

	lapic = (uint32_t *)vlapics[findid()];
	lapic[EOI] = 0;
}

void lapicsleep(size_t ms){
	uint32_t *lapic;

	lapic = (uint32_t *)vlapics[findid()];
	lapic[INITCOUNT] = ms * ticksper1ms;
	lapicticks[findid()] = 1;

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

	while(i < lapics){
		kprintf("ID: %u, P: %X, V: %X\n", \
		lapicids[i], plapics[i], vlapics[i]);
		i++;
	}
}
