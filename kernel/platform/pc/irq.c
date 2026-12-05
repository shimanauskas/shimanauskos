#include <stddef.h>
#include <stdint.h>

#include <cons.h>

#include <arch/x86/apic.h>
#include <arch/x86/port_io.h>

#include <platform/pc/pic.h>
#include <platform/pc/pit.h>
#include <platform/pc/ps2.h>

void irq_dispatch(unsigned int n);

static void irq_common(unsigned int n){
	kprintf("IRQ %X\n", n);
}

static void irq_spurious(unsigned int n){
	kprintf("Spurious IRQ %X\n", n);
}

void irq_dispatch(unsigned int n){
	switch(n){
	case 0x00:
		pit_tick = 1;
		outb(PIC1_CMD_PORT, PIC_EOI);

		break;
	case 0x01:
		kprintf("Scancode %X\n", inb(PS2_DATA_PORT));
		outb(PIC1_CMD_PORT, PIC_EOI);

		break;
	case 0x02:
	case 0x03:
	case 0x04:
	case 0x05:
	case 0x06:
		irq_common(n);
		outb(PIC1_CMD_PORT, PIC_EOI);

		break;
	case 0x07:
		outb(PIC1_CMD_PORT, 0xB);

		if(inb(PIC1_CMD_PORT) & 0x80){
			irq_common(n);
			outb(PIC1_CMD_PORT, PIC_EOI);
		}else{
			irq_spurious(n);
		}

		break;
	case 0x08:
	case 0x09:
	case 0x0A:
	case 0x0B:
	case 0x0C:
	case 0x0D:
	case 0x0E:
		irq_common(n);
		outb(PIC2_CMD_PORT, PIC_EOI);
		outb(PIC1_CMD_PORT, PIC_EOI);

		break;
	case 0x0F:
		outb(PIC2_CMD_PORT, 0xB);

		if(inb(PIC2_CMD_PORT) & 0x80){
			irq_common(n);
			outb(PIC2_CMD_PORT, PIC_EOI);
		}else{
			irq_spurious(n);
		}

		outb(PIC1_CMD_PORT, PIC_EOI);

		break;
	case 0x10:
		ticks[lapic_id()] = 1;
		lapic[LAPIC_EOI] = 0;

		break;
	case 0x11:
	case 0x12:
	case 0x13:
	case 0x14:
	case 0x15:
	case 0x16:
	case 0x17:
	case 0x18:
	case 0x19:
	case 0x1A:
	case 0x1B:
	case 0x1C:
	case 0x1D:
	case 0x1E:
		irq_common(n);
		lapic[LAPIC_EOI] = 0;

		break;
	case 0x1F:
		irq_spurious(n);
	}
}
