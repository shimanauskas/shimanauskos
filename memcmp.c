#include <stddef.h>

int memcmp(const void *str1, const void *str2, size_t n){
	char *s1 = (char *)str1;
	char *s2 = (char *)str2;
	size_t i = 0;
	int diff;

	while(i < n){
		diff = s1[i] - s2[i];

		if(diff){
			return diff;
		}

		i++;
	}

	return 0;
}
