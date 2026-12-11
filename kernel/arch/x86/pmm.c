#include <stddef.h>
#include <stdint.h>

#include <align.h>
#include <panic.h>
#include <string.h>

#include <arch/x86/cpu.h>
#include <arch/x86/paging.h>
#include <arch/x86/pmm.h>
#include <arch/x86/vmm.h>

extern uint64_t frame_stack_start[];

static uint64_t *frame_stack = frame_stack_start;
static size_t frame_stack_page = (size_t)frame_stack_start;

uint64_t alloc_frame(void){
	uint64_t frame;

	if(frame_stack == frame_stack_start){
		panic("Out of memory");
	}

	if(frame_stack > (uint64_t *)(frame_stack_page + PAGE_SIZE)){
		frame = unmap_page(frame_stack_page);
		frame_stack_page += PAGE_SIZE;
	}else{
		frame = *frame_stack;
		frame_stack++;
	}

	frame = align_down(frame, PAGE_SIZE);
	invalidate_page(map_page((size_t)zero_page, frame, PAGE_PRESENT_RW));
	memset(zero_page, 0, PAGE_SIZE);

	return frame;
}

void free_frame(uint64_t frame){
	if(frame_stack == (uint64_t *)frame_stack_page){
		frame_stack_page -= PAGE_SIZE;
		map_page(frame_stack_page, frame, PAGE_PRESENT_RW);
	}else{
		frame_stack--;
		*frame_stack = frame;
	}
}
