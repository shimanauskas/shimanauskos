#include <stddef.h>

#include <console.h>
#include <string.h>

static unsigned int x, y;

char *buffer;
unsigned int width, height;

void (*draw_char)(char c, unsigned int x, unsigned int y);

static unsigned int line_len(unsigned int n){
	return (unsigned int)strnlen(&buffer[width * n], width);
}

static void newline(void){
	unsigned int i = 0, j;
	char c;

	x = 0;
	y++;

	if(y >= height){
		while(i < height){
			j = line_len(i);

			while(j){
				draw_char(0, j, i);
				j--;
			}

			i++;

			if(i < height){
				while(j < line_len(i)){
					c = buffer[width * i + j];
					draw_char(c, j, i - 1);
					j++;
				}
			}
		}

		y = height - 1;
		memcpy(buffer, &buffer[width], width * y);
		memset(&buffer[width * y], 0, line_len(y));
	}
}

void print_char(char c){
	draw_char(0, x, y);

	if(c == '\n'){
		newline();
	}else{
		draw_char(buffer[width * y + x] = c, x, y);
		x++;

		if(x >= width){
			newline();
		}
	}

	draw_char((char)219, x, y);
}
