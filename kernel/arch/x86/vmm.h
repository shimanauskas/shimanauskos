extern char zero_page[];
extern size_t kbreak;

void *map_page(size_t vaddr, uint64_t paddr, uint64_t flags);
uint64_t unmap_page(size_t vaddr);
void *map_kbreak(uint64_t paddr, uint64_t flags);
uint64_t unmap_kbreak(void);
void change_page_permissions(const void *vaddr, uint64_t flags);
