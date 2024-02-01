#include <stddef.h>
#include <stdint.h>
#include "align.h"
#include "e820.h"
#include "hang.h"
#include "paging.h"
#include "vga.h"
#include "vmm.h"

extern uint64_t end[];
extern char *kbreak;

uint64_t *stack;

uint64_t allocframe(void){
	stack--;

	if(stack < end){
		vgaprintf("Out of memory!\n");
		hang();
	}

	return *stack;
}

void freeframe(uint64_t frame){
	*stack = frame;
	stack++;
}

void initpmm(void){
	struct e820entry *e = (struct e820entry *)E820START;
	uint64_t frame;

	stack = end;
	kbreak = (char *)align((size_t)stack, PAGE);

	while(e->type){
		if(e->type == 1 && e->start < 0x100000){
			e->type = 2;
		}
		e++;
	}

	e = (struct e820entry *)E820START;

	while(e->type){
		frame = e->start;
		while(e->type == 1 && frame < e->start + e->size){
			if(stack >= (uint64_t *)kbreak){
				mappage((uint64_t)kbreak, frame, RW | PRESENT);
				kbreak += PAGE;
			}else{
				freeframe(frame);
			}
			frame += PAGE;
		}
		e++;
	}

	kbreak = (char *)align((size_t)kbreak, PAGE);
}
