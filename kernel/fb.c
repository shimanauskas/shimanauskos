#include <stdint.h>

#include <fb.h>

FB fb;

void put_pixel(unsigned int x, unsigned int y){
	fb.fb[y * fb.pitch + x * fb.bytes_per_pixel] = 170;
	fb.fb[y * fb.pitch + x * fb.bytes_per_pixel + 1] = 170;
	fb.fb[y * fb.pitch + x * fb.bytes_per_pixel + 2] = 170;
}

void draw_char(char c){
	char *font = (char *)0x2000;
	unsigned int i = 0, j;

	while(i < 16){
		j = 0;

		while(j < 8){
			if(font[(unsigned char)c * 16 + i] & 1 << 7 >> j){
				put_pixel(j, i);
			}

			j++;
		}

		i++;
	}
}
