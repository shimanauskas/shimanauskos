#include <stddef.h>
#include <stdint.h>

#include <kprintf.h>

#include <arch/x86/lapic.h>
#include <arch/x86/port_io.h>

#include <platform/pc/irq.h>
#include <platform/pc/pic.h>
#include <platform/pc/pit.h>
#include <platform/pc/ps2.h>

static void irq_common(size_t n){
	kprintf("IRQ %X\n", n);
}

static void irq_spurious(size_t n){
	kprintf("Spurious IRQ %X\n", n);
}

void irq_dispatch(size_t n){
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
		irq_common(n);
		outb(PIC1_CMD_PORT, PIC_EOI);

		break;
	case 0x03:
		irq_common(n);
		outb(PIC1_CMD_PORT, PIC_EOI);

		break;
	case 0x04:
		irq_common(n);
		outb(PIC1_CMD_PORT, PIC_EOI);

		break;
	case 0x05:
		irq_common(n);
		outb(PIC1_CMD_PORT, PIC_EOI);

		break;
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
		irq_common(n);
		outb(PIC2_CMD_PORT, PIC_EOI);
		outb(PIC1_CMD_PORT, PIC_EOI);

		break;
	case 0x09:
		irq_common(n);
		outb(PIC2_CMD_PORT, PIC_EOI);
		outb(PIC1_CMD_PORT, PIC_EOI);

		break;
	case 0x0A:
		irq_common(n);
		outb(PIC2_CMD_PORT, PIC_EOI);
		outb(PIC1_CMD_PORT, PIC_EOI);

		break;
	case 0x0B:
		irq_common(n);
		outb(PIC2_CMD_PORT, PIC_EOI);
		outb(PIC1_CMD_PORT, PIC_EOI);

		break;
	case 0x0C:
		irq_common(n);
		outb(PIC2_CMD_PORT, PIC_EOI);
		outb(PIC1_CMD_PORT, PIC_EOI);

		break;
	case 0x0D:
		irq_common(n);
		outb(PIC2_CMD_PORT, PIC_EOI);
		outb(PIC1_CMD_PORT, PIC_EOI);

		break;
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
		irq_common(n);
		lapic[LAPIC_EOI] = 0;

		break;
	case 0x12:
		irq_common(n);
		lapic[LAPIC_EOI] = 0;

		break;
	case 0x13:
		irq_common(n);
		lapic[LAPIC_EOI] = 0;

		break;
	case 0x14:
		irq_common(n);
		lapic[LAPIC_EOI] = 0;

		break;
	case 0x15:
		irq_common(n);
		lapic[LAPIC_EOI] = 0;

		break;
	case 0x16:
		irq_common(n);
		lapic[LAPIC_EOI] = 0;

		break;
	case 0x17:
		irq_common(n);
		lapic[LAPIC_EOI] = 0;

		break;
	case 0x18:
		irq_common(n);
		lapic[LAPIC_EOI] = 0;

		break;
	case 0x19:
		irq_common(n);
		lapic[LAPIC_EOI] = 0;

		break;
	case 0x1A:
		irq_common(n);
		lapic[LAPIC_EOI] = 0;

		break;
	case 0x1B:
		irq_common(n);
		lapic[LAPIC_EOI] = 0;

		break;
	case 0x1C:
		irq_common(n);
		lapic[LAPIC_EOI] = 0;

		break;
	case 0x1D:
		irq_common(n);
		lapic[LAPIC_EOI] = 0;

		break;
	case 0x1E:
		irq_common(n);
		lapic[LAPIC_EOI] = 0;

		break;
	case 0x1F:
		irq_spurious(n);
	}
}
