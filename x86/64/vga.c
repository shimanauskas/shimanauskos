#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include "../../string.h"
#include "io.h"

#define WIDTH 80
#define HEIGHT 25
#define POSITION (WIDTH * y + x)
#define COLOR 0x700

uint8_t x = 0;
uint8_t y = 0;
uint16_t *vga = (uint16_t *)0xB8000;

static void cursor(void){
	uint16_t pos = POSITION;
 
	outb(0x3D4, 0xF);
	outb(0x3D5, (uint8_t)pos);
	outb(0x3D4, 0xE);
	outb(0x3D5, (uint8_t)(pos >> 8));

	vga[pos] = COLOR;
}

static void newline(void){
	uint16_t i = WIDTH;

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
	uint16_t i = HEIGHT;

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
		vga[POSITION] = c | COLOR;
		x++;
		if(x >= WIDTH){
			newline();
		}
	}

	cursor();
}

void vgaprintu(uint64_t val, uint8_t base){
	char digits[] = "0123456789ABCDEF";
	uint64_t remainder = val / base;

	if(remainder != 0){
		vgaprintu(remainder, base);
	}

	vgaputchar(digits[val % base]);
}

void vgaprintf(char *fmt, ...){
	uint64_t i = 0;
	va_list args;

	va_start(args, fmt);

	while(fmt[i] != '\0'){
		if(fmt[i] == '%'){
			i++;
			switch(fmt[i]){
			case 'u':
				vgaprintu(va_arg(args, uint64_t), 10);
				break;
			case 'X':
				vgaprintf("0x");
				vgaprintu(va_arg(args, uint64_t), 16);
				break;
			}
		}else{
			vgaputchar(fmt[i]);
		}
		i++;
	}

	va_end(args);
}
