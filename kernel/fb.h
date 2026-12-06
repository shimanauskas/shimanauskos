typedef struct {
	uint8_t *buf;
	unsigned int pitch;
	unsigned int width;
	unsigned int height;
	unsigned int pixel_width;
} FB;

extern FB fb;

void init_fb(void);
