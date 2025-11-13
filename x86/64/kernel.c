#include <stddef.h>
#include <stdint.h>
#include <acpi.h>
#include <asm.h>
#include <cpu.h>
#include <heap.h>
#include <kernel.h>
#include <kprintf.h>
#include <lapic.h>
#include <mm.h>
#include <string.h>
#include <vga.h>

extern char bss[], end[];

void kernel(void){
	memset(bss, 0, (size_t)(end - bss));
	vgaclear();
	printE820();
	initmm();
	parseacpi();
	maplapic();
	initlapic();
	listlapics();
	setlapictimerfreq();
	initheap();
	testheap();
	initcores();
}

void core(void){
	initlapic();

	while(1){
		lapicsleep(1000000);
		interruptsoff();
		kprintf("%u\n", currlapicid());
		interruptson();
	}
}
