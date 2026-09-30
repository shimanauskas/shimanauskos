#include <stdint.h>

#include <console.h>
#include <fb.h>

static unsigned int x, y, width, height;

static void newline(void){
	x = 0;
	y++;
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
