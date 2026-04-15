uint64_t allocframe(void);
void freeframe(uint64_t frame);
void initmm(void);
void *mappage(size_t vaddr, uint64_t paddr, uint64_t flags);
uint64_t unmappage(size_t vaddr);
void *mapkbreak(uint64_t frame, uint64_t flags);
uint64_t unmapkbreak(void);
void *bumpkbreak(ssize_t size);
