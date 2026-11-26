#include <stdint.h>

#include <cons.h>
#include <fb.h>

void init_fb(void){
	clear_rect(0, 0, fb.width, fb.height);

	cons.width = fb.width / 8;
	cons.height = fb.height / 16;

	draw_char = &fb_draw_char;
}
