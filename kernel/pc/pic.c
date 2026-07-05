#include <stddef.h>
#include <stdint.h>

#include <irq.h>
#include <pic.h>
#include <portio.h>

#define CASCADE_IRQ 2

static void wait(void){
	outb(0x80, 0);
}

static void mask_pic(uint16_t mask){
	outb(PIC1_DATA_PORT, (uint8_t)mask);
	outb(PIC2_DATA_PORT, (uint8_t)(mask >> 8));
}

void remap_pic(void){

	// ICW1: Start initialization sequence.

	outb(PIC1_CMD_PORT, 0x11);
	wait();
	outb(PIC2_CMD_PORT, 0x11);
	wait();

	// ICW2: Vector offsets.

	outb(PIC1_DATA_PORT, 0x20);
	wait();
	outb(PIC2_DATA_PORT, 0x28);
	wait();

	// ICW3: How the PICs are wired.

	outb(PIC1_DATA_PORT, 1 << CASCADE_IRQ);
	wait();
	outb(PIC2_DATA_PORT, CASCADE_IRQ);
	wait();

	// ICW4: Make the PICs use 8086 mode, not 8080 mode.

	outb(PIC1_DATA_PORT, 1);
	wait();
	outb(PIC2_DATA_PORT, 1);
	wait();

	mask_pic(0);
}

void pic1_ack(void){
	outb(PIC1_CMD_PORT, 0x20);
}

void pic2_ack(void){
	outb(PIC2_CMD_PORT, 0x20);
}
