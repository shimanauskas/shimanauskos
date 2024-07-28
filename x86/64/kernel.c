#include <stddef.h>
#include <stdint.h>
#include <acpi.h>
#include <heap.h>
#include <lapic.h>
#include <mm.h>
#include <pit.h>
#include <vga.h>

void kernel(void){
	vgaclear();
	initmm();
	initpit();
	initlapic();
	initheap();
	testpit();
	testlapictimer();
	testheap();
	printacpi();
	printE820();
}
