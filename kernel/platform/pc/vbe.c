#include <stdint.h>
#include <stddef.h>

#include <fb.h>
#include <string.h>

#include <arch/x86/paging.h>
#include <arch/x86/pmm.h>
#include <arch/x86/vmm.h>

#include <platform/pc/vbe.h>

typedef struct {
	uint16_t attributes;
	uint8_t window_a;
	uint8_t window_b;
	uint16_t granularity;
	uint16_t window_size;
	uint16_t segment_a;
	uint16_t segment_b;
	uint32_t win_func_ptr;
	uint16_t pitch;
	uint16_t width;
	uint16_t height;
	uint8_t w_char;
	uint8_t y_char;
	uint8_t planes;
	uint8_t bits_per_pixel;
	uint8_t banks;
	uint8_t memory_model;
	uint8_t bank_size;
	uint8_t image_pages;
	uint8_t reserved;
	uint8_t red_mask;
	uint8_t red_position;
	uint8_t green_mask;
	uint8_t green_position;
	uint8_t blue_mask;
	uint8_t blue_position;
	uint8_t reserved_mask;
	uint8_t reserved_position;
	uint8_t direct_color_attributes;
	uint32_t fb_paddr;
	uint8_t unused[212];
} VBE;

void init_fb(void){
	VBE *vbe = (VBE *)0x1200;
	unsigned int i = 0, fb_size = vbe->pitch * vbe->height;
	uint32_t fb_paddr = vbe->fb_paddr;

	fb.fb = (void *)kbreak;
	fb.pitch = vbe->pitch;
	fb.width = vbe->width;
	fb.height = vbe->height;
	fb.pixel_width = vbe->bits_per_pixel / 8;

	while(i < fb_size){
		map_kbreak(fb_paddr, PAGE_PRESENT_RW | PAGE_WC);
		fb_paddr += PAGE_SIZE;
		i += PAGE_SIZE;
	}

	fb.bb = (void *)kbreak;
	i = 0;

	while(i < fb.width * 4 * fb.height){
		map_kbreak(alloc_frame(), PAGE_PRESENT_RW);
		i += PAGE_SIZE;
	}

	clear_rect(0, 0, fb.width, fb.height);
}
