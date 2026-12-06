#include <stdint.h>

#include <cons.h>
#include <fb.h>
#include <font.h>

FB fb;

static void put_pixel(unsigned int x, unsigned int y){
	uint8_t *where = &fb.buf[fb.pitch * y + fb.pixel_width * x];

	where[0] = 0xAA;
	where[1] = 0xAA;
	where[2] = 0xAA;
}

static void clear_rect(unsigned int x, unsigned int y,
unsigned int width, unsigned int height){
	uint8_t *where = &fb.buf[fb.pitch * y + fb.pixel_width * x];
	unsigned int i = 0, j;

	while(i < height){
		j = 0;

		while(j < width * fb.pixel_width){
			where[j] = 0;
			where[j + 1] = 0;
			where[j + 2] = 0;
			j += fb.pixel_width;
		}

		where += fb.pitch;
		i++;
	}
}

static void fb_draw_char(char c, unsigned int x, unsigned int y){
	unsigned int i = 0, j;

	clear_rect(x * 8, y * 16, 8, 16);

	while(i < 16){
		j = 0;

		while(j < 8){
			if(font[(unsigned char)c * 16 + i] & 1 << 7 >> j){
				put_pixel(x * 8 + j, y * 16 + i);
			}

			j++;
		}

		i++;
	}
}

void init_fb(void){
	clear_rect(0, 0, fb.width, fb.height);

	cons.width = fb.width / 8;
	cons.height = fb.height / 16;

	draw_char = &fb_draw_char;
}
