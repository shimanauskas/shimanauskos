#include <stddef.h>
#include <stdint.h>
#include <heap.h>
#include "e820.h"
#include "idle.h"
#include "lapic.h"
#include "mm.h"
#include "pit.h"
#include "vga.h"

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
