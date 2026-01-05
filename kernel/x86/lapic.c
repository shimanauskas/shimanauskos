#include <stddef.h>
#include <stdint.h>

#include <asm.h>
#include <cpu.h>
#include <isr.h>
#include <kprintf.h>
#include <lapic.h>
#include <mm.h>
#include <paging.h>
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

#define APICSWENABLE (1 << 8)
#define DIVBY16 3

#define INITIPI (5 << 8)
#define STARTUPIPI (6 << 8)
#define DELIVERYPENDING (1 << 12)

static volatile uint32_t *lapic;
static uint64_t freq;
static int lapics;
static char ticks[256];

uint64_t plapic;
uint8_t lapicids[256];
char waitforbsp = 1;

void maplapic(void){
	interruptsoff();
	kprintf("Mapping local APIC: %X -> ", plapic);
	lapic = mapkbreak(plapic, PRESENT | RW | PWT | PCD);
	kprintf("%X\n", lapic);
	interruptson();
}

void initlapic(void){
	if(!lapics){
		panic("No local APICs present");
	}

	lapic[SPURIOUS] = 0x3F | APICSWENABLE;
	lapic[DIVCONF] = DIVBY16;
	lapic[TIMER] = 0x30; // Set interrupt vector, one-shot mode.
}

void setlapictimerfreq(void){
	lapic[INITCOUNT] = 0xFFFFFFFF;
	pitsleep(50000);
	freq = (lapic[INITCOUNT] - lapic[CURRCOUNT]) * 20;
	lapic[INITCOUNT] = 0;
}

void registerlapicid(uint8_t lapicid){
	lapicids[lapics] = lapicid;
	lapics++;
}

static void waitfordelivery(void){
	while(lapic[CMDLO] & DELIVERYPENDING){
		spinhint();
	}
}

void initcores(void){
	int i = 0, n;
	uint32_t selectap;

	bumpkbreak(PAGE * (size_t)lapics);

	while(i < lapics){
		if(lapicids[i] != coreid()){
			selectap = (uint32_t)lapicids[i] << 24;
			lapic[CMDHI] = selectap;
			lapic[CMDLO] = INITIPI;
			waitfordelivery();
			lapicsleep(10000);
			n = 2;

			while(n){
				lapic[CMDHI] = selectap;
				lapic[CMDLO] = 8 | STARTUPIPI;
				waitfordelivery();
				lapicsleep(200);
				n--;
			}
		}

		i++;
	}

	waitforbsp = 0;
}

void isrlapictimer(void){
	ticks[coreid()] = 0;
	lapic[EOI] = 0;
}

void lapicsleep(size_t us){
	ticks[coreid()] = 1;
	lapic[INITCOUNT] = (uint32_t)(freq * us / 1000000);

	while(ticks[coreid()]){
		spinhint();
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
	int i = 0;

	interruptsoff();
	kprintf("Local APIC IDs:");

	while(i < lapics){
		kprintf(" %u", lapicids[i]);
		i++;
	}

	kprintf("\n");
	interruptson();
}
