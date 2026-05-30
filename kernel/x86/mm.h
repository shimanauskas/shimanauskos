uint64_t alloc_frame(void);
void free_frame(uint64_t frame);
void init_mm(void);
void *map_page(size_t vaddr, uint64_t paddr, uint64_t flags);
uint64_t unmap_page(size_t vaddr);
void *map_kbreak(uint64_t frame, uint64_t flags);
uint64_t unmap_kbreak(void);
void *bump_kbreak(ssize_t size);
