#define E820START 0x500

struct e820entry{
	uint64_t start;
	uint64_t size;
	uint32_t type;
	uint32_t acpi;
};

void printe820(void);
