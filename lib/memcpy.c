#include <stddef.h>

#include <string.h>

void *memcpy(void *dest, const void *src, size_t n){
	const unsigned char *s = (unsigned char *)src;
	unsigned char *d = (unsigned char *)dest;
	size_t i = 0;

	while(i < n){
		d[i] = s[i];
		i++;
	}

	return dest;
}
