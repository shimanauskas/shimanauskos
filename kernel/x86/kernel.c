#include <stddef.h>
#include <stdint.h>
#include <unistd.h>

#include <acpi.h>
#include <asm.h>
#include <kernel.h>
#include <kprintf.h>
#include <lapic.h>
#include <mm.h>
#include <pit.h>
#include <string.h>
#include <vga.h>

extern char bss[], kernel_end[];

void kernel(void){
	memset(bss, 0, (size_t)(kernel_end - bss));
	vga_clear();
	kprintf("shimanauskOS\n");
	pit_sleep(1); // Reset the PIT.
	init_mm();
	parse_acpi();
	init_bsp_lapic();
	init_cores();
}

void core(void){
	set_ap_ready();
	wait_for_ap_go_ahead();
	init_lapic();

	while(1){
		interrupts_off();
		kprintf("%u\n", lapic_id());
		interrupts_on();
		lapic_sleep(1000000);
	}
}
