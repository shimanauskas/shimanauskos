#include <stddef.h>
#include <stdint.h>

#include <panic.h>
#include <string.h>

#include <arch/x86/cpu.h>
#include <arch/x86/layout.h>
#include <arch/x86/paging.h>
#include <arch/x86/pmm.h>
#include <arch/x86/vmm.h>

static uint64_t *frame_stack = (uint64_t *)frame_stack_start;
static uint64_t frame_stack_page = (uint64_t)frame_stack_start;

uint64_t alloc_frame(void){
	uint64_t frame;

	if(frame_stack == (uint64_t *)frame_stack_start){
		panic("Out of memory");
	}

	if((uint64_t)frame_stack > frame_stack_page + PAGE){
		frame = unmap_page(frame_stack_page);
		frame_stack_page += PAGE;
	}else{
		frame = *frame_stack;
		frame_stack++;
	}

	map_page((uint64_t)zero_page, frame, PRESENT | RW);
	invlpg(zero_page);
	memset(zero_page, 0, PAGE);

	return frame;
}

void free_frame(uint64_t frame){
	if((uint64_t)frame_stack == frame_stack_page){
		frame_stack_page -= PAGE;
		map_page(frame_stack_page, frame, PRESENT | RW);
	}else{
		frame_stack--;
		*frame_stack = frame;
	}
}
