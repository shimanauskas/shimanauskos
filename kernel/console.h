extern char *buffer;
extern unsigned int width, height;

extern void (*draw_char)(char c, unsigned int x, unsigned int y);

void print_char(char c);
void init_console(void);
