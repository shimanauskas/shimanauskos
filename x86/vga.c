#include <stddef.h>
#include <stdint.h>
#include <asm.h>
#include <string.h>
#include <vga.h>

#define WIDTH 80
#define HEIGHT 25
#define POSITION (WIDTH * y + x)
#define COLOR 0x700

static unsigned int x, y;
static uint16_t *vga = (uint16_t *)0xB8000;

static void cursor(void){
	unsigned int pos = POSITION;
 
	outb(0x3D4, 0xF);
	outb(0x3D5, (uint8_t)pos);
	outb(0x3D4, 0xE);
	outb(0x3D5, (uint8_t)(pos >> 8));

	vga[pos] = COLOR;
}

static void newline(void){
	unsigned int i = WIDTH;

	x = 0;
	y++;

	if(y >= HEIGHT){
		memcpy(vga, vga + WIDTH, WIDTH * (HEIGHT - 1) * 2);
		y = HEIGHT - 1;
	}

	while(i--){
		vga[WIDTH * y + i] = COLOR;
	}
}

void vgaclear(void){
	unsigned int i = HEIGHT;

	while(i--){
		newline();
	}

	x = 0;
	y = 0;

	cursor();
}

void vgaputchar(char c){
	if(c == '\n'){
		newline();
	}else{
		vga[POSITION] = (uint16_t)(c | COLOR);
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

void vgaprintu(size_t val, size_t base){
	char digits[] = "0123456789ABCDEF";
	size_t remainder = val / base;

	if(remainder){
		vgaprintu(remainder, base);
	}

	vgaputchar(digits[val % base]);
}
