#include <stdint.h>

#include <fb.h>

FB fb;

void put_pixel(unsigned int x, unsigned int y){
	fb.fb[y * fb.pitch + x * fb.bytes_per_pixel] = 170;
	fb.fb[y * fb.pitch + x * fb.bytes_per_pixel + 1] = 170;
	fb.fb[y * fb.pitch + x * fb.bytes_per_pixel + 2] = 170;
}

