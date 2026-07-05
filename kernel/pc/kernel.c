#include <stddef.h>
#include <stdint.h>

#include <E820.h>
#include <acpi/acpi.h>
#include <asm.h>
#include <cpu.h>
#include <idt.h>
#include <kernel.h>
#include <kprintf.h>
#include <lapic.h>
#include <pic.h>
#include <pit.h>
#include <string.h>
#include <timer.h>
#include <vga.h>

extern char bss[], kernel_end[];

void singlecore(void){
	memset(bss, 0, (size_t)(kernel_end - bss));
	clear_screen();
	kprintf("shimanauskOS\n");
	init_mm();
	remap_pic();
	init_idt();
	lidt(idt, 64 * 16 - 1);

	interrupts_on();

	init_pit();
	parse_acpi();
	init_bsp_lapic();
	init_aps();

	interrupts_off();
}

void multicore(void){
	ap_ready = 1;

	while(!(ticks[lapic_id()] & bsp_done)){
		spin_hint();
	}

	lidt(idt, 64 * 16 - 1);
	init_ap_lapic();

	while(1){
		interrupts_off();
		kprintf("%u\n", lapic_id());
		interrupts_on();
		sleep(1000000);
	}
}
