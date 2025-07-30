#include <stddef.h>
#include <align.h>

size_t align(size_t val, size_t bound){
	bound--;

	return (val + bound) & ~bound;
}
