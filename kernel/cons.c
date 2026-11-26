#include <stddef.h>

#include <cons.h>
#include <string.h>

CONS cons;

static unsigned int x, y;

void (*draw_char)(char c, unsigned int x, unsigned int y);

static unsigned int line_len(unsigned int n){
	return (unsigned int)strnlen(&cons.buffer[cons.width * n], cons.width);
}

static void newline(void){
	unsigned int i = 0, j;
	char c;

	x = 0;
	y++;

	if(y >= cons.height){
		while(i < cons.height){
			j = line_len(i);

			while(j){
				draw_char(0, j, i);
				j--;
			}

			i++;

			if(i < cons.height){
				while(j < line_len(i)){
					c = cons.buffer[cons.width * i + j];
					draw_char(c, j, i - 1);
					j++;
				}
			}
		}

		y = cons.height - 1;
		memcpy(cons.buffer, &cons.buffer[cons.width], cons.width * y);
		memset(&cons.buffer[cons.width * y], 0, line_len(y));
	}
}

void print_char(char c){
	draw_char(0, x, y);

	if(c == '\n'){
		newline();
	}else{
		draw_char(cons.buffer[cons.width * y + x] = c, x, y);
		x++;

		if(x >= cons.width){
			newline();
		}
	}

	draw_char((char)219, x, y);
}
