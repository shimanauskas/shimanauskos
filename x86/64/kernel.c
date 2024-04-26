#include <stddef.h>
#include <stdint.h>
#include <heap.h>
#include "hang.h"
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
