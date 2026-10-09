#include <stddef.h>

#include <string.h>

size_t strnlen(const char str[], size_t n){
	unsigned int i = 0;

	while(str[i] && i < n){
		i++;
	}

	return i;
}
