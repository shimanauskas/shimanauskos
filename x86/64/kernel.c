#include <stddef.h>
#include <stdint.h>
#include <acpi.h>
#include <asm.h>
#include <heap.h>
#include <kprintf.h>
#include <lapic.h>
#include <mm.h>
#include <pit.h>
#include <smp.h>
#include <string.h>
#include <vga.h>

extern char bss[], end[];

void kernel(void){
	memset(bss, 0, end - bss);
	vgaclear();
	initmm();
	printacpi();
	initpit();
	initlapic();
	initheap();
	listlapics();
	testpit();
	testlapictimer();
	testheap();
	initcores();

	while(1){
		spinlock();
		lapicsleep(100);
		kprintf("%u", currlapicid());
		spinunlock();
	}
}

void core(void){
	maplapicvectors();

	while(1){
		spinlock();
		lapicsleep(100);
		kprintf("%u", currlapicid());
		spinunlock();
	}
}
