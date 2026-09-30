typedef struct {
	uint8_t *fb;
	unsigned int pitch;
	unsigned int bytes_per_pixel;
} FB;

extern FB fb;

void put_pixel(unsigned int x, unsigned int y);
void draw_char(char c);
