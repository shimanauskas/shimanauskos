#include <stdint.h>
#include <e820.h>
#include <kprintf.h>

void printe820(void){
	struct e820entry *e = (struct e820entry *)E820START;

	kprintf("E820 map:\n");

	while(e->type){
		kprintf("%X %X %u %u\n", e->start, e->size, e->type, e->acpi);
		e++;
	}
}
