#define PAGE 0x1000
#define PRESENT 1
#define RW 2

void initmm(void);
uint64_t allocframe(void);
void freeframe(uint64_t frame);
void *mappage(uint64_t vaddr, uint64_t paddr, uint64_t flags);
uint64_t unmappage(uint64_t vaddr);
void *bumpkbreak(uint64_t size);
void printE820(void);
