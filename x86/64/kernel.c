#include <stddef.h>
#include <stdint.h>
#include <acpi.h>
#include <heap.h>
#include <lapic.h>
#include <mm.h>
#include <pit.h>
#include <string.h>
#include <vga.h>

extern char bss[];
extern size_t zeropage;

void kernel(void){
	memset(bss, 0, zeropage - (size_t)bss);
	vgaclear();
	initmm();
	printacpi();
	initpit();
	initlapic();
	initheap();
	testpit();
	testlapictimer();
	testheap();
}
