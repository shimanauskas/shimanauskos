#include <stddef.h>
#include <stdint.h>
#include <acpi.h>
#include <asm.h>
#include <heap.h>
#include <kernel.h>
#include <kprintf.h>
#include <lapic.h>
#include <mm.h>
#include <pit.h>
#include <string.h>
#include <vga.h>

extern char bss[], end[];

void kernel(void){
	memset(bss, 0, (size_t)(end - bss));
	vgaclear();
	initmm();
	parseacpi();
	listlapics();
	maplapic();
	initlapic();
	calibratelapictimer();
	initheap();
	testpit();
	testlapictimer();
	testheap();
	initcores();
}

void core(void){
	initlapic();

	while(1){
		lapicsleep(1000000);
		kprintf("%u\n", currlapicid());
	}
}
