#include <stddef.h>
#include <stdint.h>

#include <acpi.h>
#include <asm.h>
#include <cpu.h>
#include <kernel.h>
#include <kprintf.h>
#include <lapic.h>
#include <mm.h>
#include <pit.h>
#include <string.h>
#include <vga.h>

extern char bss[], kernelend[], waitforbsp;

void kernel(void){
	memset(bss, 0, (size_t)(kernelend - bss));
	vgaclear();
	pitsleep(1); // Reset PIT.
	printE820();
	initmm();
	parseacpi();
	maplapic();
	initlapic();
	listlapics();
	setlapictimerfreq();
	initcores();
}

void core(void){
	while(waitforbsp){
		spinhint();
	}

	initlapic();

	while(1){
		interruptsoff();
		kprintf("%u\n", coreid());
		interruptson();
		lapicsleep(1000000);
	}
}
