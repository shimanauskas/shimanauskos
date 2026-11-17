#include <stddef.h>
#include <stdint.h>

#include <console.h>
#include <fb.h>
#include <string.h>

#include <arch/x86/paging.h>
#include <arch/x86/pmm.h>
#include <arch/x86/vmm.h>

static char *buffer;
static unsigned int x, y, width, height;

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
			clear_rect(0, i * 16, line_len(i) * 8, 16);
			i++;
			j = 0;

			if(i < height){
				while(j < line_len(i)){
					c = buffer[i * width + j];
					draw_char(c, j * 8, i * 16 - 16);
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
	clear_rect(x * 8, y * 16, 8, 16);

	if(c == '\n'){
		newline();
	}else{
		draw_char(buffer[y * width + x] = c, x * 8, y * 16);
		x++;

		if(x >= width){
			newline();
		}
	}

	draw_char((char)219, x * 8, y * 16);
}

void init_console(void){
	unsigned int i = 0;

	buffer = (void *)kbreak;
	width = fb.width / 8;
	height = fb.height / 16;

	while(i < width * height){
		map_kbreak(alloc_frame(), PAGE_PRESENT_RW);
		i += PAGE_SIZE;
	}
}
