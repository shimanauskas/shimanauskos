#define PIC1_CMD_PORT 0x20
#define PIC1_DATA_PORT 0x21

#define PIC2_CMD_PORT 0xA0
#define PIC2_DATA_PORT 0xA1

void mask_pic(uint16_t mask);
void pic1_ack(void);
void pic2_ack(void);
void remap_pic(void);
