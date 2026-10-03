#include <stdint.h>
#include <stddef.h>

#include <console.h>
#include <fb.h>
#include <string.h>

static unsigned int x, y, width, height;

static void newline(void){
	unsigned int size = fb.width * 4 * (fb.height - 16);

	x = 0;
	y++;

	if(y >= height){
		memcpy(fb.bb, fb.bb + fb.width * 4 * 16, size);
		update_rect(0, 0, fb.width, fb.height - 16);
		y = height - 1;
	}

	clear_rect(0, fb.height - 16, fb.width, 16);
}

void print_char(char c){
	if(c == '\n'){
		newline();
	}else{
		draw_char(c, x * 8, y * 16);
		x++;

		if(x >= width){
			newline();
		}
	}
}

void init_console(void){
	width = fb.width / 8;
	height = fb.height / 16;
}
