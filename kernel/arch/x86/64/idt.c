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
} IDTEntry;

void set_idt_entry(void *addr, uint8_t flags, unsigned int n){
	IDTEntry *idt_entry = (IDTEntry *)(idt + sizeof(IDTEntry) * n);

	idt_entry->offset_low = (uint16_t)((uint64_t)addr & 0xFFFF);
	idt_entry->segment = 8;
	idt_entry->interrupt_stack_table = 0;
	idt_entry->flags = flags;
	idt_entry->offset_mid = (uint16_t)((uint64_t)addr >> 16 & 0xFFFF);
	idt_entry->offset_high = (uint32_t)((uint64_t)addr >> 32);
}
