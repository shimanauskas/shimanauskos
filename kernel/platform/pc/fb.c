#include <stdint.h>

#include <fb.h>

FB fb;

void put_pixel(unsigned int x, unsigned int y){
	unsigned int position = fb.pitch * y + fb.pixel_width * x;

	fb.fb[position] = 170;
	fb.fb[position++] = 170;
	fb.fb[position++] = 170;
}

void clear_rect(unsigned int x, unsigned int y,
unsigned int width, unsigned int height){
	uint8_t *where = &fb.fb[fb.pitch * y + fb.pixel_width * x];
	unsigned int n, position;

	while(height){
		n = width;
		position = 0;

		while(n){
			where[position] = 0;
			where[position + 1] = 0;
			where[position + 2] = 0;
			position += fb.pixel_width;
			n--;
		}

		where += fb.pitch;
		height--;
	}
}

void draw_char(char c, unsigned int x, unsigned int y){
	char *font = (char *)0x2000;
	unsigned int i = 0, j;

	while(i < 16){
		j = 0;

		while(j < 8){
			if(font[(unsigned char)c * 16 + i] & 1 << 7 >> j){
				put_pixel(x + j, y + i);
			}

			j++;
		}

		i++;
	}
}
