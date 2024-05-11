#include <stddef.h>
#include <stdint.h>
#include <heap.h>
#include <idle.h>
#include <lapic.h>
#include <pit.h>
#include <vga.h>
#include "e820.h"
#include "mm.h"

void kernel(void){
	vgaclear();
	initmm();
	initlapic();
	initheap();
	testpit();
	testlapictimer();
	testheap();
	printe820();
	hang();
}
