#include <stdint.h>

#include <console.h>
#include <fb.h>

void init_fb(void){
	clear_rect(0, 0, fb.width, fb.height);

	width = fb.width / 8;
	height = fb.height / 16;

	draw_char = &fb_draw_char;
}
