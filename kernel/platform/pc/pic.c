#include <stdint.h>

#include <arch/x86/port_io.h>

#include <platform/pc/pic.h>

#define CASCADE_IRQ 2

static void pic_write(uint16_t port, uint8_t val){
	outb(port, val);
	outb(0x80, 0);
}

static void mask_pic(uint16_t mask){
	outb(PIC1_DATA_PORT, (uint8_t)mask);
	outb(PIC2_DATA_PORT, (uint8_t)(mask >> 8));
}

void remap_pic(void){
	pic_write(PIC1_CMD_PORT, 0x11);
	pic_write(PIC2_CMD_PORT, 0x11);

	pic_write(PIC1_DATA_PORT, 0x20);
	pic_write(PIC2_DATA_PORT, 0x28);

	pic_write(PIC1_DATA_PORT, 1 << CASCADE_IRQ);
	pic_write(PIC2_DATA_PORT, CASCADE_IRQ);

	pic_write(PIC1_DATA_PORT, 1);
	pic_write(PIC2_DATA_PORT, 1);

	mask_pic(0);
}
