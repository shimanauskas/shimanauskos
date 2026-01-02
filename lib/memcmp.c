#include <stddef.h>

#include <string.h>

int memcmp(const void *str1, const void *str2, size_t n){
	const unsigned char *s1 = (unsigned char *)str1;
	const unsigned char *s2 = (unsigned char *)str2;
	int diff;

	while(n){
		diff = *s1 - *s2;

		if(diff){
			return diff;
		}

		s1++;
		s2++;
		n--;
	}

	return 0;
}
