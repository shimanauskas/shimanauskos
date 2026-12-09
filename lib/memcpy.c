#include <stddef.h>

#include <string.h>

void *memcpy(void *dest, const void *src, size_t n){
	const unsigned char *s = (unsigned char *)src;
	unsigned char *d = (unsigned char *)dest;

	while(n){
		*d = *s;
		s++;
		d++;
		n--;
	}

	return dest;
}
