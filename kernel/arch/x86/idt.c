#include <stddef.h>
#include <stdint.h>

#include <arch/x86/idt.h>
#include <arch/x86/isr.h>
#include <arch/x86/paging.h>
#include <arch/x86/pmm.h>
#include <arch/x86/vmm.h>

#define GATE_PRESENT (1 << 7)

#define TRAP_GATE (0xF | GATE_PRESENT)
#define INTERRUPT_GATE (0xE | GATE_PRESENT)

char *idt;

void init_idt(void){
	idt = map_kbreak(alloc_frame(), PAGE_PRESENT);

	set_idt_gate(isr0x00, 0, TRAP_GATE);
	set_idt_gate(isr0x01, 1, TRAP_GATE);
	set_idt_gate(isr0x02, 2, INTERRUPT_GATE);
	set_idt_gate(isr0x03, 3, TRAP_GATE);
	set_idt_gate(isr0x04, 4, TRAP_GATE);
	set_idt_gate(isr0x05, 5, TRAP_GATE);
	set_idt_gate(isr0x06, 6, TRAP_GATE);
	set_idt_gate(isr0x07, 7, TRAP_GATE);
	set_idt_gate(isr0x08, 8, TRAP_GATE);
	set_idt_gate(isr0x09, 9, TRAP_GATE);
	set_idt_gate(isr0x0A, 10, TRAP_GATE);
	set_idt_gate(isr0x0B, 11, TRAP_GATE);
	set_idt_gate(isr0x0C, 12, TRAP_GATE);
	set_idt_gate(isr0x0D, 13, TRAP_GATE);
	set_idt_gate(isr0x0E, 14, TRAP_GATE);
	set_idt_gate(isr0x0F, 15, TRAP_GATE);

	set_idt_gate(isr0x10, 16, TRAP_GATE);
	set_idt_gate(isr0x11, 17, TRAP_GATE);
	set_idt_gate(isr0x12, 18, TRAP_GATE);
	set_idt_gate(isr0x13, 19, TRAP_GATE);
	set_idt_gate(isr0x14, 20, TRAP_GATE);
	set_idt_gate(isr0x15, 21, TRAP_GATE);
	set_idt_gate(isr0x16, 22, TRAP_GATE);
	set_idt_gate(isr0x17, 23, TRAP_GATE);
	set_idt_gate(isr0x18, 24, TRAP_GATE);
	set_idt_gate(isr0x19, 25, TRAP_GATE);
	set_idt_gate(isr0x1A, 26, TRAP_GATE);
	set_idt_gate(isr0x1B, 27, TRAP_GATE);
	set_idt_gate(isr0x1C, 28, TRAP_GATE);
	set_idt_gate(isr0x1D, 29, TRAP_GATE);
	set_idt_gate(isr0x1E, 30, TRAP_GATE);
	set_idt_gate(isr0x1F, 31, TRAP_GATE);

	set_idt_gate(isr0x20, 32, INTERRUPT_GATE);
	set_idt_gate(isr0x21, 33, INTERRUPT_GATE);
	set_idt_gate(isr0x22, 34, INTERRUPT_GATE);
	set_idt_gate(isr0x23, 35, INTERRUPT_GATE);
	set_idt_gate(isr0x24, 36, INTERRUPT_GATE);
	set_idt_gate(isr0x25, 37, INTERRUPT_GATE);
	set_idt_gate(isr0x26, 38, INTERRUPT_GATE);
	set_idt_gate(isr0x27, 39, INTERRUPT_GATE);
	set_idt_gate(isr0x28, 40, INTERRUPT_GATE);
	set_idt_gate(isr0x29, 41, INTERRUPT_GATE);
	set_idt_gate(isr0x2A, 42, INTERRUPT_GATE);
	set_idt_gate(isr0x2B, 43, INTERRUPT_GATE);
	set_idt_gate(isr0x2C, 44, INTERRUPT_GATE);
	set_idt_gate(isr0x2D, 45, INTERRUPT_GATE);
	set_idt_gate(isr0x2E, 46, INTERRUPT_GATE);
	set_idt_gate(isr0x2F, 47, INTERRUPT_GATE);

	set_idt_gate(isr0x30, 48, INTERRUPT_GATE);
	set_idt_gate(isr0x31, 49, INTERRUPT_GATE);
	set_idt_gate(isr0x32, 50, INTERRUPT_GATE);
	set_idt_gate(isr0x33, 51, INTERRUPT_GATE);
	set_idt_gate(isr0x34, 52, INTERRUPT_GATE);
	set_idt_gate(isr0x35, 53, INTERRUPT_GATE);
	set_idt_gate(isr0x36, 54, INTERRUPT_GATE);
	set_idt_gate(isr0x37, 55, INTERRUPT_GATE);
	set_idt_gate(isr0x38, 56, INTERRUPT_GATE);
	set_idt_gate(isr0x39, 57, INTERRUPT_GATE);
	set_idt_gate(isr0x3A, 58, INTERRUPT_GATE);
	set_idt_gate(isr0x3B, 59, INTERRUPT_GATE);
	set_idt_gate(isr0x3C, 60, INTERRUPT_GATE);
	set_idt_gate(isr0x3D, 61, INTERRUPT_GATE);
	set_idt_gate(isr0x3E, 62, INTERRUPT_GATE);
	set_idt_gate(isr0x3F, 63, INTERRUPT_GATE);
}
