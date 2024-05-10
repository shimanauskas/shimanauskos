#define E820START 0x500

struct e820entry{
	uint64_t start, size;
	uint32_t type, acpi;
};

void printe820(void);
