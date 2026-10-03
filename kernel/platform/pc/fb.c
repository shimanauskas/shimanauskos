#include <stdint.h>

#include <fb.h>

FB fb;

void update_rect(unsigned int x, unsigned int y,
unsigned int width, unsigned int height){
	unsigned int fb_position, bb_position;
	uint8_t *fb_where = &fb.fb[fb.pitch * y + fb.pixel_width * x];
	uint8_t *bb_where = &fb.bb[fb.width * 4 * y + 4 * x];

	while(height){
		fb_position = 0;
		bb_position = 0;

		while(bb_position < width * 4){
			fb_where[fb_position] = bb_where[bb_position];
			fb_where[fb_position + 1] = bb_where[bb_position + 1];
			fb_where[fb_position + 2] = bb_where[bb_position + 2];
			fb_position += fb.pixel_width;
			bb_position += 4;
		}

		fb_where += fb.pitch;
		bb_where += fb.width * 4;
		height--;
	}
}

void clear_rect(unsigned int x, unsigned int y,
unsigned int width, unsigned int height){
	uint8_t *where = &fb.bb[fb.width * 4 * y + 4 * x];
	unsigned int i = 0, j;

	while(i < height){
		j = 0;

		while(j < width * 4){
			where[j] = 0;
			where[j + 1] = 0;
			where[j + 2] = 0;
			j += 4;
		}

		where += fb.width * 4;
		i++;
	}

	update_rect(x, y, width, height);
}

void put_pixel(unsigned int x, unsigned int y){
	unsigned int position = fb.width * y * 4 + 4 * x;

	fb.bb[position] = 170;
	fb.bb[position++] = 170;
	fb.bb[position++] = 170;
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

	update_rect(x, y, 8, 16);
}
