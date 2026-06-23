#include <stddef.h>
#include <stdint.h>

#include <asm.h>
#include <lapic.h>
#include <mm.h>
#include <paging.h>
#include <panic.h>
#include <pit.h>

#define ID (0x20 / 4)
#define EOI (0xB0 / 4)
#define SPURIOUS (0xF0 / 4)
#define CMD_LO (0x300 / 4)
#define CMD_HI (0x310 / 4)
#define LVT_TIMER (0x320 / 4)
#define TIMER_INIT_COUNT (0x380 / 4)
#define TIMER_CURR_COUNT (0x390 / 4)
#define TIMER_DIV_CONF (0x3E0 / 4)

#define DELIVERY_PENDING (1 << 12)

#define APIC_SW_ENABLE (1 << 8)
#define TIMER_DIV_BY_16 3
#define TIMER_MODE_ONE_SHOT (0 << 17)

#define INIT_IPI (5 << 8)
#define STARTUP_IPI (6 << 8)

static volatile uint32_t *lapic;
static uint64_t freq;
static unsigned int lapics;
static uint8_t ticks[256], lapic_ids[256], ap_ready, bsp_done;

uint64_t lapic_frame = 0xFEE00000;

static void wait_for_ipi_delivery(void){
	while(lapic[CMD_LO] & DELIVERY_PENDING){
		spin_hint();
	}
}

static void send_init_ipi(uint8_t lapic_id){
	lapic[CMD_HI] = (uint32_t)lapic_id << 24;
	lapic[CMD_LO] = INIT_IPI;
	wait_for_ipi_delivery();
}

static void send_startup_ipi(uint8_t lapic_id){
	lapic[CMD_HI] = (uint32_t)lapic_id << 24;
	lapic[CMD_LO] = 8 | STARTUP_IPI;
	wait_for_ipi_delivery();
}

static void set_lapic_timer(size_t us){
	uint64_t count = freq * us / 1000000;

	if(count & (uint64_t)-0x100000000){
		panic("Local APIC timer duration too long");
	}

	ticks[lapic_id()] = 0;
	lapic[TIMER_INIT_COUNT] = (uint32_t)count;
}

static void lapic_timer_wait(void){
	while(!ticks[lapic_id()]){
		spin_hint();
	}
}

static void wait_for_ap(size_t us){
	set_lapic_timer(us);

	while(!(ticks[lapic_id()] | ap_ready)){
		spin_hint();
	}

	lapic[TIMER_INIT_COUNT] = 0;
}

void register_lapic_id(uint8_t lapic_id){
	if(lapics != 256){
		lapic_ids[lapics] = lapic_id;
		lapics++;
	}
}

void init_ap_lapic(void){
	lapic[SPURIOUS] = 0x3F | APIC_SW_ENABLE;
	lapic[TIMER_DIV_CONF] = TIMER_DIV_BY_16;
	lapic[LVT_TIMER] = 0x30 | TIMER_MODE_ONE_SHOT;
}

void init_bsp_lapic(void){
	lapic = map_kbreak(lapic_frame, PRESENT | RW | PWT | PCD);
	init_ap_lapic();

	set_pit(10000);
	lapic[TIMER_INIT_COUNT] = 0xFFFFFFFF;
	pit_wait();
	freq = ~lapic[TIMER_CURR_COUNT] * 100;
	lapic[TIMER_INIT_COUNT] = 0;
}

uint8_t lapic_id(void){
	return (uint8_t)(lapic[ID] >> 24);
}

void lapic_ack(void){
	lapic[EOI] = 0;
}

void isr_lapic_timer(void){
	ticks[lapic_id()] = 1;
	lapic_ack();
}

void lapic_sleep(size_t us){
	set_lapic_timer(us);
	lapic_timer_wait();
}

void init_aps(void){
	unsigned int i = 0;

	while(i < lapics){
		if(lapic_ids[i] != lapic_id()){
			map_kbreak(alloc_frame(), PRESENT | RW);
			ap_ready = 0;

			send_init_ipi(lapic_ids[i]);
			lapic_sleep(10000);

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

void set_ap_ready(void){
	ap_ready = 1;
}

void wait_for_ap_go_ahead(void){
	while(!(ticks[lapic_id()] & bsp_done)){
		spin_hint();
	}
}
