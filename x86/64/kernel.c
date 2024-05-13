#include <stddef.h>
#include <stdint.h>
#include <heap.h>
#include <lapic.h>
#include <pit.h>
#include <vga.h>
#include "e820.h"
#include "mm.h"

void kernel(void){
	vgaclear();
	initmm();
	initpit();
	initlapic();
	initheap();
	testpit();
	testlapictimer();
	testheap();
	printe820();
}
