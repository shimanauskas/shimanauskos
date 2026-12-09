#include <stddef.h>
#include <stdint.h>

#include <asm.h>
#include <panic.h>
#include <timer.h>

#include <arch/x86/apic.h>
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

#define INIT_IPI (5 << 8)
#define STARTUP_IPI (6 << 8)

#define IPI_DELIVERY_PENDING (1 << 12)

static uint64_t freq;

uint64_t lapic_frame = 0xFEE00000;
unsigned int apics;
uint8_t apic_ids[256];

volatile uint32_t *lapic;
volatile uint8_t ticks[256], ap_init_done;

static void send_ipi(uint8_t apic_id, uint32_t interrupt_cmd){
	lapic[LAPIC_ICR_HIGH] = (uint32_t)apic_id << 24;
	lapic[LAPIC_ICR_LOW] = interrupt_cmd;

	while(lapic[LAPIC_ICR_LOW] & IPI_DELIVERY_PENDING){
		spin_hint();
	}
}

static void set_lapic_timer(size_t useconds){
	const uint64_t count = freq * useconds / 1000000;

	if(count > 0xFFFFFFFF){
		panic("Local APIC timer duration too long");
	}

	interrupts_off();

	ticks[lapic_id()] = 0;
	lapic[LAPIC_TIMER_INIT_COUNT] = (uint32_t)count;

	interrupts_on();
}

static void lapic_timer_wait(void){
	while(!ticks[lapic_id()]){
		spin_hint();
	}
}

static void wait_for_ap(uint8_t apic_id, size_t useconds){
	set_timer(useconds);

	while((ticks[lapic_id()] | ticks[apic_id]) == 0){
		spin_hint();
	}

	lapic[LAPIC_TIMER_INIT_COUNT] = 0;
}

void init_ap_lapic(void){
	lapic[LAPIC_SPURIOUS] = 0x3F | LAPIC_SW_ENABLE;
	lapic[LAPIC_TIMER_DIV_CONF] = LAPIC_TIMER_DIV_BY_16;
	lapic[LAPIC_LVT_TIMER] = 0x30;
}

void init_bsp_lapic(void){
	if(apics){
		lapic = map_kbreak(lapic_frame, PAGE_PRESENT_RW | PAGE_UC);
		init_ap_lapic();

		set_timer(10000);
		lapic[LAPIC_TIMER_INIT_COUNT] = 0xFFFFFFFF;
		wait();
		freq = ~lapic[LAPIC_TIMER_CURR_COUNT] * 100;
		lapic[LAPIC_TIMER_INIT_COUNT] = 0;

		set_timer = &set_lapic_timer;
		wait = &lapic_timer_wait;
	}else{
		// Map dummy local APIC to read zero as local APIC ID.

		lapic = map_kbreak(alloc_frame(), PAGE_PRESENT);
	}
}

uint8_t lapic_id(void){
	return (uint8_t)(lapic[LAPIC_ID] >> 24);
}

void init_aps(void){
	unsigned int i = 0;
	uint8_t apic_id;

	while(i < apics){
		apic_id = apic_ids[i];

		if(apic_id != lapic_id()){
			// Allocate AP stack.

			map_kbreak(alloc_frame(), PAGE_PRESENT_RW);

			send_ipi(apic_id, INIT_IPI);
			sleep(10000);

			send_ipi(apic_id, 9 | STARTUP_IPI);
			wait_for_ap(apic_id, 1000);

			if(ticks[apic_id]){
				ticks[apic_id] = 0;
			}else{
				send_ipi(apic_id, 8 | STARTUP_IPI);
				wait_for_ap(apic_id, 200000);

				if(ticks[apic_id]){
					ticks[apic_id] = 0;
				}
			}
		}

		i++;
	}

	ap_init_done = 1;
}
