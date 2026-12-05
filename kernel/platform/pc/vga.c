#include <stddef.h>
#include <stdint.h>

#include <cons.h>
#include <string.h>

#include <platform/pc/vga.h>

#define WIDTH 80
#define HEIGHT 25
#define COLOR (7 << 8)

static uint16_t *vga = (uint16_t *)0xB8000;

static void vga_draw_char(char c, unsigned int x, unsigned int y){
	vga[WIDTH * y + x] = (unsigned char)c | COLOR;
}

void init_vga(void){
	memset(vga, 0, WIDTH * HEIGHT * 2);

	cons.width = WIDTH;
	cons.height = HEIGHT;

	draw_char = &vga_draw_char;
}
