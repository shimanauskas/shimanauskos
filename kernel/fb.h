typedef struct {
	uint8_t *fb;
	unsigned int pitch;
	unsigned int width;
	unsigned int height;
	unsigned int pixel_width;
} FB;

extern FB fb;

void clear_rect(unsigned int x, unsigned int y,
unsigned int width, unsigned int height);
void fb_draw_char(char c, unsigned int x, unsigned int y);
void init_fb(void);
