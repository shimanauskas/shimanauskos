typedef struct {
	char *buf;
	uint32_t width;
	uint32_t height;
} CONS;

extern CONS cons;

extern void (*draw_char)(char c, unsigned int x, unsigned int y);

void kprintf(const char *fmt, ...);
void init_cons(void);
