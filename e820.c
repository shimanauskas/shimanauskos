#include <stdint.h>
#include "e820.h"
#include "vga.h"

void printe820(void){
	struct e820entry *e = (struct e820entry *)E820START;

	vgaprintf("E820 map:\n");

	while(e->type){
		vgaprintf("%X %X %X\n", e->start, e->size, e->type);
		e++;
	}
}
