#include <stdint.h>

#include <arch/x86/idt.h>

typedef struct {
	uint16_t offset_low;
	uint16_t segment;
	uint8_t interrupt_stack_table;
	uint8_t flags;
	uint16_t offset_mid;
	uint32_t offset_high;
	uint32_t reserved;
} IDTGate;

void set_idt_gate(void *isr, uint8_t flags, unsigned int n){
	IDTGate *idt_gate = (IDTGate *)(idt + sizeof(IDTGate) * n);

	idt_gate->offset_low = (uint16_t)((uint64_t)isr & 0xFFFF);
	idt_gate->segment = 8;
	idt_gate->interrupt_stack_table = 0;
	idt_gate->flags = flags | 0x80;
	idt_gate->offset_mid = (uint16_t)((uint64_t)isr >> 16 & 0xFFFF);
	idt_gate->offset_high = (uint32_t)((uint64_t)isr >> 32);
}
