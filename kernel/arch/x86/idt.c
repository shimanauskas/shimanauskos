#include <stddef.h>
#include <stdint.h>

#include <arch/x86/idt.h>
#include <arch/x86/isr.h>
#include <arch/x86/paging.h>
#include <arch/x86/pmm.h>
#include <arch/x86/vmm.h>

#define TRAP 0x8F
#define INTERRUPT 0x8E

char *idt;

void init_idt(void){
	idt = map_kbreak(alloc_frame(), PRESENT);

	set_idt_entry(isr0x00, TRAP, 0);
	set_idt_entry(isr0x01, TRAP, 1);
	set_idt_entry(isr0x02, INTERRUPT, 2);
	set_idt_entry(isr0x03, TRAP, 3);
	set_idt_entry(isr0x04, TRAP, 4);
	set_idt_entry(isr0x05, TRAP, 5);
	set_idt_entry(isr0x06, TRAP, 6);
	set_idt_entry(isr0x07, TRAP, 7);
	set_idt_entry(isr0x08, TRAP, 8);
	set_idt_entry(isr0x09, TRAP, 9);
	set_idt_entry(isr0x0A, TRAP, 10);
	set_idt_entry(isr0x0B, TRAP, 11);
	set_idt_entry(isr0x0C, TRAP, 12);
	set_idt_entry(isr0x0D, TRAP, 13);
	set_idt_entry(isr0x0E, TRAP, 14);
	set_idt_entry(isr0x0F, TRAP, 15);

	set_idt_entry(isr0x10, TRAP, 16);
	set_idt_entry(isr0x11, TRAP, 17);
	set_idt_entry(isr0x12, TRAP, 18);
	set_idt_entry(isr0x13, TRAP, 19);
	set_idt_entry(isr0x14, TRAP, 20);
	set_idt_entry(isr0x15, TRAP, 21);
	set_idt_entry(isr0x16, TRAP, 22);
	set_idt_entry(isr0x17, TRAP, 23);
	set_idt_entry(isr0x18, TRAP, 24);
	set_idt_entry(isr0x19, TRAP, 25);
	set_idt_entry(isr0x1A, TRAP, 26);
	set_idt_entry(isr0x1B, TRAP, 27);
	set_idt_entry(isr0x1C, TRAP, 28);
	set_idt_entry(isr0x1D, TRAP, 29);
	set_idt_entry(isr0x1E, TRAP, 30);
	set_idt_entry(isr0x1F, TRAP, 31);

	set_idt_entry(isr0x20, INTERRUPT, 32);
	set_idt_entry(isr0x21, INTERRUPT, 33);
	set_idt_entry(isr0x22, INTERRUPT, 34);
	set_idt_entry(isr0x23, INTERRUPT, 35);
	set_idt_entry(isr0x24, INTERRUPT, 36);
	set_idt_entry(isr0x25, INTERRUPT, 37);
	set_idt_entry(isr0x26, INTERRUPT, 38);
	set_idt_entry(isr0x27, INTERRUPT, 39);
	set_idt_entry(isr0x28, INTERRUPT, 40);
	set_idt_entry(isr0x29, INTERRUPT, 41);
	set_idt_entry(isr0x2A, INTERRUPT, 42);
	set_idt_entry(isr0x2B, INTERRUPT, 43);
	set_idt_entry(isr0x2C, INTERRUPT, 44);
	set_idt_entry(isr0x2D, INTERRUPT, 45);
	set_idt_entry(isr0x2E, INTERRUPT, 46);
	set_idt_entry(isr0x2F, INTERRUPT, 47);

	set_idt_entry(isr0x30, INTERRUPT, 48);
	set_idt_entry(isr0x31, INTERRUPT, 49);
	set_idt_entry(isr0x32, INTERRUPT, 50);
	set_idt_entry(isr0x33, INTERRUPT, 51);
	set_idt_entry(isr0x34, INTERRUPT, 52);
	set_idt_entry(isr0x35, INTERRUPT, 53);
	set_idt_entry(isr0x36, INTERRUPT, 54);
	set_idt_entry(isr0x37, INTERRUPT, 55);
	set_idt_entry(isr0x38, INTERRUPT, 56);
	set_idt_entry(isr0x39, INTERRUPT, 57);
	set_idt_entry(isr0x3A, INTERRUPT, 58);
	set_idt_entry(isr0x3B, INTERRUPT, 59);
	set_idt_entry(isr0x3C, INTERRUPT, 60);
	set_idt_entry(isr0x3D, INTERRUPT, 61);
	set_idt_entry(isr0x3E, INTERRUPT, 62);
	set_idt_entry(isr0x3F, INTERRUPT, 63);
}
