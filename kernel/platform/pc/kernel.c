#include <stddef.h>
#include <stdint.h>

#include <asm.h>
#include <console.h>
#include <kernel.h>
#include <kprintf.h>
#include <string.h>
#include <timer.h>

#include <arch/x86/apic.h>
#include <arch/x86/cpu.h>
#include <arch/x86/idt.h>
#include <arch/x86/layout.h>
#include <arch/x86/paging.h>
#include <arch/x86/pmm.h>
#include <arch/x86/vmm.h>

#include <platform/pc/acpi/acpi.h>
#include <platform/pc/e820.h>
#include <platform/pc/kernel.h>
#include <platform/pc/pic.h>
#include <platform/pc/pit.h>
#include <platform/pc/vbe.h>
#include <platform/pc/vga.h>

void init_bsp(void){
	memset(bss_start, 0, (size_t)(bss_end - bss_start));
	clear_screen();
	kprintf("shimanauskOS\n");
	init_mm();
	init_fb();
	init_console();
	remap_pic();
	init_idt();
	load_idt();

	interrupts_on();

	init_pit();
	parse_acpi();
	init_bsp_lapic();
	init_aps();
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
