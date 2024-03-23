uint64_t allocframe(void);
uint64_t mappage(uint64_t vaddr, uint64_t paddr, uint16_t flags);
void *bumpkbreak(uint64_t size);
void initmm(void);
void printe820(void);
