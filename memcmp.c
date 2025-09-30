#include <stddef.h>
#include <string.h>

int memcmp(const void *str1, const void *str2, size_t n){
	unsigned char *s1 = (unsigned char *)str1;
	unsigned char *s2 = (unsigned char *)str2;
	size_t i = 0;
	int diff;

	while(i < n){
		if((diff = s1[i] - s2[i])){
			return diff;
		}

		i++;
	}

	return 0;
}
