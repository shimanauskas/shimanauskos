#include <stddef.h>
#include <stdint.h>

#include <cpu.h>
#include <layout.h>
#include <paging.h>
#include <panic.h>
#include <pmm.h>
#include <string.h>
#include <vmm.h>

static uint64_t *frame_stack = (uint64_t *)FRAME_STACK_START;
static uint64_t frame_stack_page = (uint64_t)FRAME_STACK_START;

uint64_t alloc_frame(void){
	uint64_t frame;

	if(frame_stack == (uint64_t *)FRAME_STACK_START){
		panic("Out of memory");
	}

	if((uint64_t)frame_stack > frame_stack_page + PAGE){
		frame = unmap_page(frame_stack_page);
		frame_stack_page += PAGE;
	}else{
		frame = *frame_stack;
		frame_stack++;
	}

	map_page(ZERO_PAGE, frame, PRESENT | RW);
	invlpg((void *)ZERO_PAGE);
	memset((void *)ZERO_PAGE, 0, PAGE);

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
