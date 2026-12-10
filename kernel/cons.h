typedef struct {
	char *buf;
	uint32_t width;
	uint32_t height;
} CONS;

extern CONS cons;

void kprintf(const char *fmt, ...);
void init_cons(void);
