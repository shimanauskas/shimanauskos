#include <stddef.h>
#include <stdint.h>
#include <asm.h>
#include <cpu.h>
#include <isr.h>
#include <kprintf.h>
#include <lapic.h>
#include <mm.h>
#include <panic.h>
#include <pit.h>

#define EOI (0xB0 / 4)
#define SPURIOUS (0xF0 / 4)
#define CMDLO (0x300 / 4)
#define CMDHI (0x310 / 4)
#define TIMER (0x320 / 4)
#define INITCOUNT (0x380 / 4)
#define CURRCOUNT (0x390 / 4)
#define DIVCONF (0x3E0 / 4)

static uint8_t tick[256], wait = 1;
static uint64_t freq;
uint8_t lapicids[256];
static volatile uint32_t *lapic;
static size_t lapics;

void setlapicaddr(uint64_t addr){
	lapic = (uint32_t *)addr;
}

void maplapic(void){
	interruptsoff();
	kprintf("Mapping local APIC: %X -> ", lapic);
	lapic = mapkbreak((uint64_t)lapic, PCD | PWT | RW | PRESENT);
	kprintf("%X\n", lapic);
	interruptson();
}

void initlapic(void){
	if(!lapics){
		panic("No local APICs present");
	}

	lapic[SPURIOUS] = 0x13F;
	lapic[DIVCONF] = 3;
	lapic[TIMER] = 0x30;
}

void setlapictimerfreq(void){
	lapic[INITCOUNT] = 0xFFFFFFFF;
	pitsleep(50);
	freq = (lapic[INITCOUNT] - lapic[CURRCOUNT]) * 20;
}

void registerlapicid(uint8_t lapicid){
	lapicids[lapics] = lapicid;
	lapics++;
}

void waitforbsp(void){
	while(wait){
		pause();
	}
}

void initcores(void){
	size_t i, j;

	bumpkbreak(PAGE * (lapics + 1));
	i = 0;

	while(i < lapics){
		if(lapicids[i] != currlapicid()){
			lapic[CMDHI] = (uint32_t)lapicids[i] << 24;
			lapic[CMDLO] = 0xC500;
			lapic[CMDHI] = (uint32_t)lapicids[i] << 24;
			lapic[CMDLO] = 0x8500;
			lapicsleep(10000);
			j = 0;

			while(j < 2) {
				lapic[CMDHI] = (uint32_t)lapicids[i] << 24;
				lapic[CMDLO] = 0x608;
				lapicsleep(200);
				j++;
			}
		}

		i++;
	}

	wait = 0;
}

void isrlapictimer(void){
	tick[currlapicid()] = 0;
	lapic[EOI] = 0;
}

void lapicsleep(size_t us){
	tick[currlapicid()] = 1;
	lapic[INITCOUNT] = (uint32_t)(freq * (uint64_t)us / 1000000);

	while(tick[currlapicid()]){
		pause();
	}
}

void isrlapicdefault(size_t n){
	isrcommon(n);
	lapic[EOI] = 0;
}

void isrlapicspurious(size_t n){
	isrspurious(n);
	lapic[EOI] = 0;
}

void listlapics(void){
	size_t i = 0;

	interruptsoff();
	kprintf("Local APIC IDs:");

	while(i < lapics){
		kprintf(" %u", lapicids[i]);
		i++;
	}

	kprintf("\n");
	interruptson();
}
