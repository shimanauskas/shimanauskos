typedef struct {
	uint8_t *buf;
	uint32_t pitch;
	uint32_t width;
	uint32_t height;
	uint32_t pixel_width;
} FB;

extern FB fb;

void draw_char(char c, unsigned int x, unsigned int y);
void init_fb(void);
