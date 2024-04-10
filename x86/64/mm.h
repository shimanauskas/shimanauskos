#define PAGE 0x1000
#define PRESENT 1
#define RW 2

uint64_t allocframe(void);
uint64_t mappage(uint64_t vaddr, uint64_t paddr, uint16_t flags);
void *bumpkbreak(uint64_t size);
void initmm(void);
void printe820(void);
