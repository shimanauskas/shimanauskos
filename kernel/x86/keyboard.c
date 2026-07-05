#include <stdint.h>

#include <keyboard.h>
#include <kprintf.h>
#include <portio.h>
#include <ps2.h>

void irq_keyboard(void){
	kprintf("Keyboard IRQ\nScancode %X\n", inb(PS2_DATA_PORT));
}
