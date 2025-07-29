#include <stddef.h>

void *memset(void *dest, int val, size_t n){
	char *d = (char *)dest;

	while(n--){
		*d++ = val;
	}

	return dest;
}
