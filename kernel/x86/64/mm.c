#include <stddef.h>
#include <stdint.h>
#include <unistd.h>

#include <E820.h>
#include <align.h>
#include <asm.h>
#include <cpu.h>
#include <kprintf.h>
#include <layout.h>
#include <mm.h>
#include <paging.h>
#include <panic.h>
#include <string.h>

#define ZERO_PAGE_OFFSET 0x10000
#define ZERO_PAGE (KERNEL_VADDR + ZERO_PAGE_OFFSET)

#define VADDR_MASK 0xFFFFFFFFFFFF
#define PADDR_MASK 0xFFFFFFFFFFFFF

#define USABLE 1

typedef struct {
	uint64_t start;
	uint64_t size;
	uint32_t type;
	uint32_t acpi;
} E820Entry;

static uint64_t *frame_stack = (uint64_t *)FRAME_STACK_START;
static uint64_t frame_stack_page = (uint64_t)FRAME_STACK_START - PAGE;

static uint64_t *pml1 = (uint64_t *)0xFFFF800000000000;
static uint64_t *pml2 = (uint64_t *)0xFFFF804000000000;
static uint64_t *pml3 = (uint64_t *)0xFFFF804020000000;
static uint64_t *pml4 = (uint64_t *)0xFFFF804020100000;

uint64_t kbreak = (uint64_t)ZERO_PAGE + PAGE;

static uint64_t pml1_index(uint64_t vaddr){
	return (vaddr & VADDR_MASK) >> 12;
}

static uint64_t pml2_index(uint64_t vaddr){
	return (vaddr & VADDR_MASK) >> 21;
}

static uint64_t pml3_index(uint64_t vaddr){
	return (vaddr & VADDR_MASK) >> 30;
}

static uint64_t pml4_index(uint64_t vaddr){
	return (vaddr & VADDR_MASK) >> 39;
}

static int table_empty(uint64_t *entry){
	unsigned int n = PAGE / sizeof(*entry);

	entry = (uint64_t *)((uint64_t)entry & (uint64_t)~PAGE_MASK);

	while(n){
		if(*entry & PRESENT){
			return 0;
		}

		entry++;
		n--;
	}

	return 1;
}

uint64_t alloc_frame(void){
	uint64_t frame;

	if(frame_stack == (uint64_t *)FRAME_STACK_START){
		panic("Out of memory");
	}

	if((uint64_t)frame_stack > frame_stack_page + PAGE){
		frame = unmap_page(frame_stack_page);
		frame_stack_page += PAGE;
	}else{
		frame = *frame_stack;
		frame_stack++;
	}

	pml1[pml1_index(ZERO_PAGE)] = frame | PRESENT | RW;
	invlpg((void *)ZERO_PAGE);
	memset((void *)ZERO_PAGE, 0, PAGE);

	return frame;
}

void free_frame(uint64_t frame){
	frame &= PADDR_MASK & ~PAGE_MASK;

	if((uint64_t)frame_stack == frame_stack_page){
		frame_stack_page -= PAGE;
		map_page(frame_stack_page, frame, PRESENT | RW);
	}else{
		frame_stack--;
		*frame_stack = frame;
	}
}

void init_mm(void){
	E820Entry *entry = (E820Entry *)E820_START;
	uint64_t frame, entry_end;

	while(entry->type){
		if(entry->type == USABLE){
			if((entry->acpi & E820_ACPI_MASK) == E820_ACPI_USABLE){
				frame = align(entry->start, PAGE);
				entry_end = entry->start + entry->size;
				entry_end &= (uint64_t)~PAGE_MASK;

				if(frame < 0x100000){
					frame = 0x100000;
				}

				while(frame < entry_end){
					free_frame(frame);
					frame += PAGE;
				}
			}
		}

		entry++;
	}
}

void *map_page(uint64_t vaddr, uint64_t paddr, uint64_t flags){
	if(!(pml4[pml4_index(vaddr)] & PRESENT)){
		pml4[pml4_index(vaddr)] = alloc_frame() | PRESENT | RW;
	}

	if(!(pml3[pml3_index(vaddr)] & PRESENT)){
		pml3[pml3_index(vaddr)] = alloc_frame() | PRESENT | RW;
	}

	if(!(pml2[pml2_index(vaddr)] & PRESENT)){
		pml2[pml2_index(vaddr)] = alloc_frame() | PRESENT | RW;
	}

	pml1[pml1_index(vaddr)] = paddr | flags;

	return (void *)vaddr;
}

uint64_t unmap_page(uint64_t vaddr){
	uint64_t frame = pml1[pml1_index(vaddr)];

	pml1[pml1_index(vaddr)] = 0;

	if(table_empty(&pml1[pml1_index(vaddr)])){
		free_frame(pml2[pml2_index(vaddr)]);
		pml2[pml2_index(vaddr)] = 0;

		if(table_empty(&pml2[pml2_index(vaddr)])){
			free_frame(pml3[pml3_index(vaddr)]);
			pml3[pml3_index(vaddr)] = 0;

			if(table_empty(&pml3[pml3_index(vaddr)])){
				free_frame(pml4[pml4_index(vaddr)]);
				pml4[pml4_index(vaddr)] = 0;
			}
		}
	}

	invlpg((void *)vaddr);

	return frame;
}

void *map_kbreak(uint64_t frame, uint64_t flags){
	uint64_t ret = kbreak;

	if(align(kbreak, PAGE) == 0){
		panic("Out of kernel address space");
	}

	map_page(align(kbreak, PAGE), frame, flags);
	kbreak += PAGE;

	return (void *)ret;
}

uint64_t unmap_kbreak(void){
	kbreak -= PAGE;

	return unmap_page(align(kbreak, PAGE));
}

void *bump_kbreak(ssize_t size){
	size_t n;
	uint64_t new_kbreak = kbreak + (uint64_t)size, ret = kbreak;

	if(size > 0){
		n = (align(new_kbreak, PAGE) - align(kbreak, PAGE)) / PAGE;

		while(n){
			map_kbreak(alloc_frame(), PRESENT | RW);
			n--;
		}
	}

	if(size < 0){
		n = (align(kbreak, PAGE) - align(new_kbreak, PAGE)) / PAGE;

		while(n){
			free_frame(unmap_kbreak());
			n--;
		}
	}

	kbreak = new_kbreak;

	return (void *)ret;
}
