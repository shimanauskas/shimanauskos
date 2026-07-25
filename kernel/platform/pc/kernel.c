#include <stddef.h>
#include <stdint.h>

#include <asm.h>
#include <kernel.h>
#include <kprintf.h>
#include <string.h>
#include <timer.h>

#include <arch/x86/cpu.h>
#include <arch/x86/idt.h>
#include <arch/x86/lapic.h>
#include <arch/x86/layout.h>

#include <platform/pc/E820.h>
#include <platform/pc/acpi/acpi.h>
#include <platform/pc/pic.h>
#include <platform/pc/pit.h>
#include <platform/pc/vga.h>

void singlecore(void){
	memset(bss_start, 0, (size_t)(bss_end - bss_start));
	clear_screen();
	kprintf("shimanauskOS\n");
	init_mm();
	remap_pic();
	init_idt();
	lidt();

	interrupts_on();

	init_pit();
	parse_acpi();
	init_bsp_lapic();
	init_aps();

	interrupts_off();
}

void multicore(void){
	ap_started[lapic_id()] = 1;

	while(!(ticks[lapic_id()] & ap_init_done)){
		spin_hint();
	}

	lidt();
	init_ap_lapic();

	while(1){
		interrupts_off();

		kprintf("%u\n", lapic_id());

		interrupts_on();

		sleep(1000000);
	}
}
