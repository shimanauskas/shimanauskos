#include <stdint.h>

#include <console.h>
#include <fb.h>

static unsigned int x;

void print_char(char c){
	draw_char(c, x * 8, 0);
	x++;
}
