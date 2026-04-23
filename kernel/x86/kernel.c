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

extern char bss[], kernelend[];

void kernel(void){
	memset(bss, 0, (size_t)(kernelend - bss));
	vgaclear();
	kprintf("shimanauskOS\n");
	pitsleep(1); // Reset the PIT.
	initmm();
	parseacpi();
	initbsplapic();
	initcores();
}

void core(void){
	setapready();
	waitforapgoahead();
	initlapic();

	while(1){
		interruptsoff();
		kprintf("%u\n", lapicid());
		interruptson();
		lapicsleep(1000000);
	}
}
