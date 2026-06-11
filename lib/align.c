#include <stddef.h>

#include <align.h>

size_t align_down(const size_t val, const size_t bound){
	return val & -bound;
}

size_t align_up(const size_t val, const size_t bound){
	return (val + bound - 1) & -bound;
}
