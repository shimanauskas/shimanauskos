#include <stddef.h>
#include <stdint.h>

#include <asm.h>
#include <cons.h>
#include <fb.h>
#include <string.h>
#include <timer.h>

#include <arch/x86/apic.h>
#include <arch/x86/cpu.h>
#include <arch/x86/idt.h>
#include <arch/x86/paging.h>
#include <arch/x86/pmm.h>
#include <arch/x86/vmm.h>

#include <platform/pc/acpi/acpi.h>
#include <platform/pc/e820.h>
#include <platform/pc/pic.h>
#include <platform/pc/pit.h>
#include <platform/pc/vbe.h>

void init_bsp(void);
void init_ap(void);
void kmain(void);

extern char bss_start[];
extern const char bss_end[];

void init_bsp(void){
	memset(bss_start, 0, (size_t)(bss_end - bss_start));
	remap_pic();
	init_mm();
	init_vbe();
	init_fb();
	init_cons();
	kprintf("shimanauskOS\n");
	init_idt();
	load_idt();

	interrupts_on();

	init_pit();
	parse_acpi();
	init_bsp_lapic();
	init_aps();

	// Allocate BSP stack.

	map_kbreak(alloc_frame(), PAGE_PRESENT_RW);

	interrupts_off();
}

void init_ap(void){
	ticks[lapic_id()] = 1;

	load_idt();
	init_ap_lapic();

	while(ticks[lapic_id()] | !ap_init_done){
		spin_hint();
	}
}

void kmain(void){
	while(1){
		kprintf("%u\n", lapic_id());

		interrupts_on();

		sleep(1000000);

		interrupts_off();
	}
}
