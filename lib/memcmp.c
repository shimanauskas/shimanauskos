#include <stddef.h>

#include <string.h>

int memcmp(const void *str1, const void *str2, size_t n){
	const unsigned char *s1 = (unsigned char *)str1;
	const unsigned char *s2 = (unsigned char *)str2;

	while(n){
		if(*s1 != *s2){
			return *s1 - *s2;
		}

		s1++;
		s2++;
		n--;
	}

	return 0;
}
