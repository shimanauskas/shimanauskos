#include <stddef.h>

#include <string.h>

void *memcpy(void *dest, const void *src, size_t n){
	unsigned char *d = (unsigned char *)dest;
	const unsigned char *s = (unsigned char *)src;

	while(n){
		*d = *s;
		s++;
		d++;
		n--;
	}

	return dest;
}
