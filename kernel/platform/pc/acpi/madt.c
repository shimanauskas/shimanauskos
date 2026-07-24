#include <stddef.h>
#include <stdint.h>

#include <checksum.h>
#include <string.h>

#include <arch/x86/lapic.h>

#include <platform/pc/acpi/acpi.h>
#include <platform/pc/acpi/madt.h>

#define SIG_APIC 0x43495041

#define ENABLED 1
#define ONLINE_CAPABLE (1 << 1)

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
	uint8_t processor_id;
	uint8_t lapic_id;
	uint32_t flags;
} MADTEntry0;

typedef struct {
	MADTEntry header;
	uint16_t reserved;
	uint64_t addr_override;
} MADTEntry5;

void handle_madt(const SDTHeader *sdt){
	MADTHeader *madt_header = (MADTHeader *)sdt;
	MADTEntry *madt_entry;
	MADTEntry0 *madt_entry0;
	MADTEntry5 *madt_entry5;
	size_t addr = (size_t)madt_header + sizeof(MADTHeader);

	if(sdt->sig != SIG_APIC){
		return;
	}

	if(checksum(sdt, sdt->size) != 0){
		return;
	}

	lapic_frame = madt_header->addr;

	while(addr < (size_t)sdt + sdt->size){
		madt_entry = (MADTEntry *)addr;

		switch(madt_entry->type){
		case 0:
			madt_entry0 = (MADTEntry0 *)madt_entry;

			if(madt_entry0->flags & ENABLED){
				register_lapic_id(madt_entry0->lapic_id);

				break;
			}

			if(madt_entry0->flags & ONLINE_CAPABLE){
				register_lapic_id(madt_entry0->lapic_id);
			}

			break;
		case 5:
			madt_entry5 = (MADTEntry5 *)madt_entry;
			lapic_frame = madt_entry5->addr_override;
		}

		addr += madt_entry->size;
	}
}
