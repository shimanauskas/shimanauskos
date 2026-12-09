#include <stddef.h>

#include <align.h>

size_t align_down(size_t val, size_t bound){
	return val & -bound;
}

size_t align_up(size_t val, size_t bound){
	return (val + bound - 1) & -bound;
}
