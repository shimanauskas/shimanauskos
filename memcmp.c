#include <stddef.h>

int memcmp(const void *str1, const void *str2, size_t n){
	char *s1 = (char *)str1;
	char *s2 = (char *)str2;
	size_t i = 0;
	int ret;

	while(i < n){
		ret = s1[i] - s2[i];

		if(ret){
			return ret;
		}

		i++;
	}

	return 0;
}
