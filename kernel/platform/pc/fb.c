#include <stdint.h>

#include <fb.h>

FB fb;

void put_pixel(unsigned int x, unsigned int y){
	unsigned int position = fb.pitch * y + fb.pixel_width * x;

	fb.fb[position] = 170;
	fb.fb[position++] = 170;
	fb.fb[position++] = 170;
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
