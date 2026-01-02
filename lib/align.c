#include <stddef.h>

#include <align.h>

size_t align(const size_t val, const size_t bound){
	return (val + bound - 1) & -bound;
}
