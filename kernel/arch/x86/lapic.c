#include <stddef.h>
#include <stdint.h>

#include <asm.h>
#include <panic.h>
#include <timer.h>

#include <arch/x86/lapic.h>
#include <arch/x86/paging.h>
#include <arch/x86/pmm.h>
#include <arch/x86/vmm.h>

#define LAPIC_ID (0x20 / 4)
#define LAPIC_SPURIOUS (0xF0 / 4)
#define LAPIC_ICR_LOW (0x300 / 4)
#define LAPIC_ICR_HIGH (0x310 / 4)
#define LAPIC_LVT_TIMER (0x320 / 4)
#define LAPIC_TIMER_INIT_COUNT (0x380 / 4)
#define LAPIC_TIMER_CURR_COUNT (0x390 / 4)
#define LAPIC_TIMER_DIV_CONF (0x3E0 / 4)

#define LAPIC_SW_ENABLE (1 << 8)
#define LAPIC_TIMER_DIV_BY_16 3
#define LAPIC_TIMER_MODE_ONE_SHOT (0 << 17)

#define INIT_IPI (5 << 8)
#define STARTUP_IPI (6 << 8)

#define IPI_DELIVERY_PENDING (1 << 12)

static uint64_t freq;
static unsigned int lapics;
static uint8_t lapic_ids[256];

volatile uint32_t *lapic;
uint64_t lapic_frame = 0xFEE00000;
uint8_t ticks[256], ap_ready, bsp_done;

static void wait_for_ipi_delivery(void){
	while(lapic[LAPIC_ICR_LOW] & IPI_DELIVERY_PENDING){
		spin_hint();
	}
}

static void send_startup_ipi(uint8_t lapic_id){
	lapic[LAPIC_ICR_HIGH] = (uint32_t)lapic_id << 24;
	lapic[LAPIC_ICR_LOW] = 8 | STARTUP_IPI;
	wait_for_ipi_delivery();
}

static void set_lapic_timer(size_t useconds){
	uint64_t count = freq * useconds / 1000000;

	if(count & (uint64_t)-0x100000000){
		panic("Local APIC timer duration too long");
	}

	ticks[lapic_id()] = 0;
	lapic[LAPIC_TIMER_INIT_COUNT] = (uint32_t)count;
}

static void lapic_timer_wait(void){
	while(!ticks[lapic_id()]){
		spin_hint();
	}
}

static void wait_for_ap(size_t useconds){
	set_timer(useconds);

	while(!(ticks[lapic_id()] | ap_ready)){
		spin_hint();
	}

	lapic[LAPIC_TIMER_INIT_COUNT] = 0;
}

void register_lapic_id(uint8_t lapic_id){
	if(lapics != 256){
		lapic_ids[lapics] = lapic_id;
		lapics++;
	}
}

void init_ap_lapic(void){
	lapic[LAPIC_SPURIOUS] = 0x3F | LAPIC_SW_ENABLE;
	lapic[LAPIC_TIMER_DIV_CONF] = LAPIC_TIMER_DIV_BY_16;
	lapic[LAPIC_LVT_TIMER] = 0x30 | LAPIC_TIMER_MODE_ONE_SHOT;
}

void init_bsp_lapic(void){
	lapic = map_kbreak(lapic_frame, PRESENT | RW | PWT | PCD);
	init_ap_lapic();

	set_timer(10000);
	lapic[LAPIC_TIMER_INIT_COUNT] = 0xFFFFFFFF;
	wait();
	freq = ~lapic[LAPIC_TIMER_CURR_COUNT] * 100;

	lapic[LAPIC_TIMER_INIT_COUNT] = 0;

	set_timer = &set_lapic_timer;
	wait = &lapic_timer_wait;
}

uint8_t lapic_id(void){
	return (uint8_t)(lapic[LAPIC_ID] >> 24);
}

void init_aps(void){
	unsigned int i = 0;

	while(i < lapics){
		if(lapic_ids[i] != lapic_id()){
			map_kbreak(alloc_frame(), PRESENT | RW);
			ap_ready = 0;

			lapic[LAPIC_ICR_HIGH] = (uint32_t)lapic_ids[i] << 24;
			lapic[LAPIC_ICR_LOW] = INIT_IPI;
			wait_for_ipi_delivery();
			sleep(10000);

			send_startup_ipi(lapic_ids[i]);
			wait_for_ap(1000);

			if(ap_ready){
				ticks[lapic_ids[i]] = 1;
			}else{
				send_startup_ipi(lapic_ids[i]);
				wait_for_ap(200000);

				if(ap_ready){
					ticks[lapic_ids[i]] = 1;
				}
			}
		}

		i++;
	}

	map_kbreak(alloc_frame(), PRESENT | RW);
	ticks[lapic_id()] = 1;
	bsp_done = 1;
}
