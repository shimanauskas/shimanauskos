#include <types.h>
#include "e820.h"
#include "hang.h"
#include "heap.h"
#include "pit.h"
#include "pmm.h"
#include "vga.h"
#include "vmm.h"

void kernel(void){
	vgaclear();
	initvmm();
	initpmm();
	initheap();
	testpit();
	testheap();
	printe820();
	hang();
}
