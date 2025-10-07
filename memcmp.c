#include <stddef.h>
#include <string.h>

int memcmp(const void *str1, const void *str2, size_t n){
	unsigned char *s1 = (unsigned char *)str1;
	unsigned char *s2 = (unsigned char *)str2;
	int diff;

	while(n){
		if((diff = *s1++ - *s2++)){
			return diff;
		}

		n--;
	}

	return 0;
}
