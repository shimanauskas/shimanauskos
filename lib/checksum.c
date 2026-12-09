#include <stddef.h>
#include <stdint.h>

#include <checksum.h>

uint8_t checksum(const void *src, size_t n){
	const uint8_t *s = (uint8_t *)src;
	uint8_t sum = 0;

	while(n){
		sum = (uint8_t)(sum + *s);
		s++;
		n--;
	}

	return sum;
}
