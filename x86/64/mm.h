#define E820START 0x500
#define PAGE 0x1000
#define PRESENT 1
#define RW 2

struct e820entry{
	uint64_t start;
	uint64_t size;
	uint32_t type;
	uint32_t acpi;
};

uint64_t allocframe(void);
uint64_t mappage(uint64_t vaddr, uint64_t paddr, uint16_t flags);
void *bumpkbreak(uint64_t size);
void initmm(void);
void printe820(void);
