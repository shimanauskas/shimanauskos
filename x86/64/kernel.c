#include <stddef.h>
#include <stdint.h>
#include "e820.h"
#include "hang.h"
#include "heap.h"
#include "pit.h"
#include "pmm.h"
#include "vga.h"

void kernel(void){
	vgaclear();
	initpmm();
	initheap();
	testpit();
	testheap();
	printe820();
	hang();
}
