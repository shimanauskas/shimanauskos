#include <types.h>
#include "e820.h"
#include "hang.h"
#include "heap.h"
#include "mm.h"
#include "pit.h"
#include "vga.h"

void kernel(void){
	vgaclear();
	initmm();
	initheap();
	testpit();
	testheap();
	printe820();
	hang();
}
