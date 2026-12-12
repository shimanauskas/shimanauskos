typedef struct {
	uint64_t sig;
	uint8_t sum;
	char oem_id[6];
	uint8_t revision;
	uint32_t rsdt;
} RSDP;

typedef struct {
	RSDP rsdp;
	uint32_t size;
	uint64_t xsdt;
	uint8_t sum;
	uint8_t reserved[3];
} XSDP;

typedef struct {
	uint32_t sig;
	uint32_t size;
	uint8_t revision;
	uint8_t sum;
	char oem_id[6];
	char oem_table_id[8];
	uint32_t oem_revision;
	uint32_t creator_id;
	uint32_t creator_revision;
} SDTHeader;

void parse_madt(const SDTHeader *sdt);
void parse_acpi(void);
