#include <paging.h>

void initmm(void);
uint64_t allocframe(void);
void freeframe(uint64_t frame);
void *mappage(uint64_t vaddr, uint64_t paddr, uint64_t flags);
uint64_t unmappage(uint64_t vaddr);
void *mapkbreak(uint64_t frame, uint64_t flags);
void *bumpkbreak(uint64_t size);
void printE820(void);
