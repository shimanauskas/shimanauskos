#include <stdint.h>

#include <arch/x86/idt.h>

typedef struct {
	uint16_t offset_low;
	uint16_t segment;
	uint8_t ist;
	uint8_t type_attr;
	uint16_t offset_mid;
	uint32_t offset_high;
	uint32_t reserved;
} IDTGate;

void set_idt_gate(void *isr, unsigned int n, uint8_t type_attr){
	IDTGate *idt_gate = (IDTGate *)(idt + sizeof(IDTGate) * n);

	idt_gate->offset_low = (uint16_t)((uint64_t)isr & 0xFFFF);
	idt_gate->segment = 8;
	idt_gate->type_attr = type_attr | 0x80;
	idt_gate->offset_mid = (uint16_t)((uint64_t)isr >> 16 & 0xFFFF);
	idt_gate->offset_high = (uint32_t)((uint64_t)isr >> 32);
}
