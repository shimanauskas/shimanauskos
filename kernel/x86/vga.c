#include <stddef.h>
#include <stdint.h>

#include <portio.h>
#include <string.h>
#include <vga.h>

#define WIDTH 80
#define HEIGHT 25
#define POSITION (WIDTH * y + x)
#define COLOR (7 << 8)

static unsigned int x, y;
static uint16_t *vga = (uint16_t *)0xB8000;

static void cursor(void){
	unsigned int position = POSITION;
 
	outb(0x3D4, 0xF);
	outb(0x3D5, (uint8_t)position);
	outb(0x3D4, 0xE);
	outb(0x3D5, (uint8_t)(position >> 8));
	vga[position] = COLOR;
}

static void newline(void){
	x = 0;
	y++;

	if(y >= HEIGHT){
		memcpy(vga, vga + WIDTH, WIDTH * (HEIGHT - 1) * 2);
		y = HEIGHT - 1;
	}

	memset(&vga[WIDTH * y], 0, WIDTH * 2);
}

void vgaclear(void){
	memset(vga, 0, WIDTH * HEIGHT * 2);
	x = 0;
	y = 0;
	cursor();
}

void vgaputchar(char c){
	if(c == '\n'){
		newline();
	}else{
		vga[POSITION] = (uint16_t)c | COLOR;
		x++;

		if(x >= WIDTH){
			newline();
		}
	}

	cursor();
}

void vgaprints(const char *str){
	while(*str){
		vgaputchar(*str);
		str++;
	}
}

void vgaprintu(size_t val, size_t radix){
	char digits[] = "0123456789ABCDEF";
	size_t quotient = val / radix;

	if(quotient){
		vgaprintu(quotient, radix);
	}

	vgaputchar(digits[val % radix]);
}
