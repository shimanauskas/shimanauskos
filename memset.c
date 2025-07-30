#include <stddef.h>
#include <string.h>

void *memset(void *dest, int val, size_t n){
	char *d = (char *)dest;

	while(n--){
		*d++ = (char)val;
	}

	return dest;
}
