#include <stdint.h>

#include <arch/x86/port_io.h>

#include <platform/pc/pic.h>

#define CASCADE_IRQ 2

static void wait(void){
	outb(0x80, 0);
}

static void mask_pic(uint16_t mask){
	outb(PIC1_DATA_PORT, (uint8_t)mask);
	outb(PIC2_DATA_PORT, (uint8_t)(mask >> 8));
}

void remap_pic(void){
	outb(PIC1_CMD_PORT, 0x11);
	wait();
	outb(PIC2_CMD_PORT, 0x11);
	wait();

	outb(PIC1_DATA_PORT, 0x20);
	wait();
	outb(PIC2_DATA_PORT, 0x28);
	wait();

	outb(PIC1_DATA_PORT, 1 << CASCADE_IRQ);
	wait();
	outb(PIC2_DATA_PORT, CASCADE_IRQ);
	wait();

	outb(PIC1_DATA_PORT, 1);
	wait();
	outb(PIC2_DATA_PORT, 1);
	wait();

	mask_pic(0);
}
