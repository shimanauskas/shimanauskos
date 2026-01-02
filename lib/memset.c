#include <stddef.h>

#include <string.h>

void *memset(void *dest, int val, size_t n){
	unsigned char *d = (unsigned char *)dest;

	while(n){
		*d = (unsigned char)val;
		d++;
		n--;
	}

	return dest;
}
