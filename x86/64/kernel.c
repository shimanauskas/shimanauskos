#include <stddef.h>
#include <stdint.h>
#include <acpi.h>
#include <asm.h>
#include <heap.h>
#include <kprintf.h>
#include <lapic.h>
#include <mm.h>
#include <pit.h>
#include <string.h>
#include <vga.h>

extern char bss[], end[];

void kernel(void){
	memset(bss, 0, end - bss);
	vgaclear();
	initmm();
	printacpi();
	listlapics();
	initpit();
	maplapics();
	initlapic();
	calibratelapic();
	initheap();
	testpit();
	testlapictimer();
	testheap();
	initcores();

	while(1){
		lapicsleep(100);
		kprintf("%u", currlapicid());
	}
}

void core(void){
	initlapic();

	while(1){
		lapicsleep(100);
		kprintf("%u", currlapicid());
	}
}
