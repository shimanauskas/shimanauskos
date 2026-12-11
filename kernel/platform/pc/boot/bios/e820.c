#include <stddef.h>
#include <stdint.h>

#include <align.h>
#include <panic.h>

#include <arch/x86/paging.h>
#include <arch/x86/pmm.h>

#include <platform/pc/boot.h>

// We assume a terminating null entry.

typedef struct {
	uint64_t start;
	uint64_t size;
	uint32_t type;
	uint32_t acpi;
} E820Entry;

static void sort_e820(void){
	E820Entry *entry, entry_a, entry_b;
	int swapped = 1;

	while(swapped){
		swapped = 0;
		entry = (E820Entry *)(0x500 + sizeof(*entry));

		while(entry->type){
			entry_a = *(entry - 1);
			entry_b = *entry;

			if(entry_a.start > entry_b.start){
				*(entry - 1) = entry_b;
				*entry = entry_a;
				swapped = 1;
			}

			entry++;
		}
	}
}

static void validate_e820(void){
	const E820Entry *entry_a = (E820Entry *)0x500;
	const E820Entry *entry_b = entry_a + 1;

	sort_e820();

	while(entry_b->type){
		if(entry_a->start + entry_a->size < entry_a->start){
			panic("E820 entry size overflow");
		}

		if(entry_a->start + entry_a->size > entry_b->start){
			panic("E820 entry overlap");
		}

		entry_a++;
		entry_b++;
	}
}

void init_mm(void){
	const E820Entry *entry = (E820Entry *)0x500;
	uint64_t frame, entry_end;

	validate_e820();
	frame = 0x30000;

	while(frame < 0x80000){
		free_frame(frame);
		frame += PAGE_SIZE;
	}

	while(entry->type){
		if(entry->type == 1 && entry->acpi == 1){
			frame = align_up(entry->start, PAGE_SIZE);
			entry_end = entry->start + entry->size;
			entry_end = align_down(entry_end, PAGE_SIZE);

			if(frame < 0x100000){
				frame = 0x100000;
			}

			while(frame < entry_end){
				free_frame(frame);
				frame += PAGE_SIZE;
			}
		}

		entry++;
	}
}
