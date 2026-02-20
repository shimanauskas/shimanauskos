#include <stddef.h>
#include <stdint.h>
#include <unistd.h>

#include <asm.h>
#include <isr.h>
#include <kprintf.h>
#include <lapic.h>
#include <mm.h>
#include <paging.h>
#include <panic.h>
#include <pit.h>

#define ID (0x20 / 4)
#define EOI (0xB0 / 4)
#define SPURIOUS (0xF0 / 4)
#define CMDLO (0x300 / 4)
#define CMDHI (0x310 / 4)
#define LVTTIMER (0x320 / 4)
#define TIMERINITCOUNT (0x380 / 4)
#define TIMERCURRCOUNT (0x390 / 4)
#define TIMERDIVCONF (0x3E0 / 4)

#define DELIVERYPENDING (1 << 12)

#define APICSWENABLE (1 << 8)
#define TIMERDIVBY16 3
#define TIMERMODEONESHOT (0 << 17)

#define INITIPI (5 << 8)
#define STARTUPIPI (6 << 8)

static volatile uint32_t *lapic;
static uint64_t lapicframe, freq;
static unsigned int lapics;
static uint8_t ticks[256], lapicids[256], apready, bspdone;

static void allocstack(void){
	bumpkbreak(PAGE);
	*(size_t *)0x1000 = (size_t)bumpkbreak(0);
}

static void waitfordelivery(void){
	while(lapic[CMDLO] & DELIVERYPENDING){
		spinhint();
	}
}

static void sendstartupipi(uint32_t selectap){
	lapic[CMDHI] = selectap;
	lapic[CMDLO] = 8 | STARTUPIPI;
	waitfordelivery();
}

static void settimer(size_t us){
	ticks[lapicid()] = 0;
	lapic[TIMERINITCOUNT] = (uint32_t)(freq * us / 1000000);
}

void setlapicframe(uint64_t frame){
	lapicframe = frame;
}

void registerlapicid(uint8_t lapicid){
	lapicids[lapics] = lapicid;
	lapics++;
}

void initlapic(void){
	lapic[SPURIOUS] = 0x3F | APICSWENABLE;
	lapic[TIMERDIVCONF] = TIMERDIVBY16;
	lapic[LVTTIMER] = 0x30 | TIMERMODEONESHOT;
}

void initbsplapic(void){
	if(!lapics){
		panic("No local APICs present");
	}

	lapic = mapkbreak(lapicframe, PRESENT | RW | PWT | PCD);
	initlapic();
	lapic[TIMERINITCOUNT] = 0xFFFFFFFF;
	pitsleep(50000);
	freq = (lapic[TIMERINITCOUNT] - lapic[TIMERCURRCOUNT]) * 20;
	lapic[TIMERINITCOUNT] = 0;
}

uint8_t lapicid(void){
	return (uint8_t)(lapic[ID] >> 24);
}

void initcores(void){
	unsigned int i = 0;
	uint32_t selectap;

	while(i < lapics){
		if(lapicids[i] != lapicid()){
			apready = 0;
			allocstack();
			selectap = (uint32_t)lapicids[i] << 24;
			lapic[CMDHI] = selectap;
			lapic[CMDLO] = INITIPI;
			waitfordelivery();
			lapicsleep(10000);
			sendstartupipi(selectap);
			settimer(1000);

			while(!ticks[lapicid()] && !apready){
				spinhint();
			}

			lapic[TIMERINITCOUNT] = 0;

			if(apready){
				ticks[lapicids[i]] = 1;
			}else{
				sendstartupipi(selectap);
				settimer(200000);

				while(!ticks[lapicid()] && !apready){
					spinhint();
				}

				lapic[TIMERINITCOUNT] = 0;

				if(apready){
					ticks[lapicids[i]] = 1;
				}
			}
		}

		i++;
	}

	allocstack();
	ticks[lapicid()] = 1;
	bspdone = 1;
}

void lapicack(void){
	lapic[EOI] = 0;
}

void isrlapictimer(void){
	ticks[lapicid()] = 1;
	lapicack();
}

void lapicsleep(size_t us){
	settimer(us);

	while(!ticks[lapicid()]){
		spinhint();
	}
}

void listlapics(void){
	unsigned int i = 0;

	interruptsoff();
	kprintf("Local APIC IDs:");

	while(i < lapics){
		kprintf(" %u", lapicids[i]);
		i++;
	}

	kprintf("\n");
	interruptson();
}

void setapready(void){
	apready = 1;
}

void waitforapgoahead(void){
	while(!ticks[lapicid()] || !bspdone){
		spinhint();
	}
}
