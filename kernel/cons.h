typedef struct {
	char *buffer;
	unsigned int width;
	unsigned int height;
} CONS;

extern CONS cons;

extern void (*draw_char)(char c, unsigned int x, unsigned int y);

void print_char(char c);
void kprintf(const char *fmt, ...);
void init_cons(void);
