#include <stddef.h>
#include <stdint.h>

#include <panic.h>

#include <arch/x86/apic.h>

#include <platform/pc/acpi/acpi.h>
#include <platform/pc/acpi/madt.h>

#define ENABLED 1

typedef struct {
	SDTHeader header;
	uint32_t addr;
	uint32_t flags;
} MADTHeader;

typedef struct {
	uint8_t type;
	uint8_t size;
} MADTEntry;

typedef struct {
	MADTEntry header;
	uint8_t acpi_processor_id;
	uint8_t apic_id;
	uint32_t flags;
} MADTEntry0;

typedef struct {
	MADTEntry header;
	uint16_t reserved;
	uint64_t addr_override;
} MADTEntry5;

void handle_madt(const SDTHeader *sdt){
	const MADTHeader *madt_header = (MADTHeader *)sdt;
	const MADTEntry *madt_entry;
	const MADTEntry0 *madt_entry0;
	const MADTEntry5 *madt_entry5;
	size_t addr = (size_t)madt_header + sizeof(MADTHeader);

	lapic_frame = madt_header->addr;
	apics = 0;

	while(addr + sizeof(MADTEntry) < (size_t)sdt + sdt->size){
		madt_entry = (MADTEntry *)addr;

		if(madt_entry->size < sizeof(MADTEntry)){
			panic("MADT entry size incorrect");
		}

		switch(madt_entry->type){
		case 0:
			if(madt_entry->size != sizeof(MADTEntry0)){
				panic("MADT entry type 0 size incorrect");
			}

			madt_entry0 = (MADTEntry0 *)madt_entry;

			if(madt_entry0->flags & ENABLED && apics < 256){
				apic_ids[apics] = madt_entry0->apic_id;
				apics++;
			}

			break;
		case 5:
			if(madt_entry->size != sizeof(MADTEntry5)){
				panic("MADT entry type 5 size incorrect");
			}

			madt_entry5 = (MADTEntry5 *)madt_entry;
			lapic_frame = madt_entry5->addr_override;
		}

		addr += madt_entry->size;
	}
}
