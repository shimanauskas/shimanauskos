typedef struct {
	uint8_t *fb;
	uint8_t *bb;
	unsigned int pitch;
	unsigned int width;
	unsigned int height;
	unsigned int pixel_width;
} FB;

extern FB fb;

void update_rect(unsigned int x, unsigned int y,
unsigned int width, unsigned int height);
void clear_rect(unsigned int x, unsigned int y,
unsigned int width, unsigned int height);
void put_pixel(unsigned int x, unsigned int y);
void draw_char(char c, unsigned int x, unsigned int y);
