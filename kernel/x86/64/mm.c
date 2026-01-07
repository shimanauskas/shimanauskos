#include <stddef.h>
#include <stdint.h>

#include <E820.h>
#include <align.h>
#include <asm.h>
#include <cpu.h>
#include <kprintf.h>
#include <mm.h>
#include <paging.h>
#include <panic.h>
#include <string.h>

#define USABLE 1

#define ZEROPAGE 0xFFFFFFFF80008000

typedef struct {
	uint64_t start;
	uint64_t size;
	uint32_t type;
	uint32_t acpi;
	uint64_t reserved;
} E820Entry;

static uint64_t *stack = (uint64_t *)0xFFFFFFFF80000000;
static uint64_t stackbottom = (uint64_t)0xFFFFFFFF7FFFF000;

static uint64_t *pml1 = (uint64_t *)0xFFFF800000000000;
static uint64_t *pml2 = (uint64_t *)0xFFFF804000000000;
static uint64_t *pml3 = (uint64_t *)0xFFFF804020000000;
static uint64_t *pml4 = (uint64_t *)0xFFFF804020100000;

uint64_t kbreak = (uint64_t)0xFFFFFFFF80009000;

static void handleentry(E820Entry *entry){
	uint64_t frame, end;

	if(entry->type == USABLE && (entry->acpi & 3) == 1){
		frame = align(entry->start, PAGE);
		end = (entry->start + entry->size) & (uint64_t)-PAGE;

		while(frame < end){
			freeframe(frame);
			frame += PAGE;
		}
	}
}

static uint8_t pageempty(uint64_t *entry){
	int n = PAGE / 8;
	uint8_t present = 0;

	entry = (uint64_t *)((int64_t)entry & -PAGE);

	while(n){
		present = (uint8_t)(present | (*entry & PRESENT));
		entry++;
		n--;
	}

	return !present;
}

void initmm(void){
	E820Entry *entry = (E820Entry *)E820START;

	while(entry->type){
		if(entry->start >= 0x100000){
			handleentry(entry);
		}

		entry++;
	}
}

uint64_t allocframe(void){
	uint64_t frame, pml1index = (ZEROPAGE & 0xFFFFFFFFFFFF) >> 12;

	if(stack >= (uint64_t *)0xFFFFFFFF80000000){
		panic("Out of memory");
	}

	if((uint64_t)stack > stackbottom + PAGE){
		frame = unmappage(stackbottom);
		stackbottom += PAGE;
	}else{
		frame = *stack;
		stack++;
	}

	pml1[pml1index] = frame | PRESENT | RW;
	invlpg((void *)ZEROPAGE);
	memset((void *)ZEROPAGE, 0, PAGE);

	return frame;
}

void freeframe(uint64_t frame){
	frame &= 0xFFFFFFFFFF000;

	if((uint64_t)stack <= stackbottom){
		stackbottom -= PAGE;
		mappage(stackbottom, frame, PRESENT | RW);
	}else{
		stack--;
		*stack = frame;
	}
}

void *mappage(uint64_t vaddr, uint64_t paddr, uint64_t flags){
	uint64_t pml1index = (vaddr & 0xFFFFFFFFFFFF) >> 12;
	uint64_t pml2index = (vaddr & 0xFFFFFFFFFFFF) >> 21;
	uint64_t pml3index = (vaddr & 0xFFFFFFFFFFFF) >> 30;
	uint64_t pml4index = (vaddr & 0xFFFFFFFFFFFF) >> 39;

	if(!(pml4[pml4index] & PRESENT)){
		pml4[pml4index] = allocframe() | PRESENT | RW;
	}

	if(!(pml3[pml3index] & PRESENT)){
		pml3[pml3index] = allocframe() | PRESENT | RW;
	}

	if(!(pml2[pml2index] & PRESENT)){
		pml2[pml2index] = allocframe() | PRESENT | RW;
	}

	pml1[pml1index] = paddr | flags;

	return (void *)vaddr;
}

uint64_t unmappage(uint64_t vaddr){
	uint64_t pml1index = (vaddr & 0xFFFFFFFFFFFF) >> 12;
	uint64_t pml2index = (vaddr & 0xFFFFFFFFFFFF) >> 21;
	uint64_t pml3index = (vaddr & 0xFFFFFFFFFFFF) >> 30;
	uint64_t pml4index = (vaddr & 0xFFFFFFFFFFFF) >> 39;

	uint64_t frame = pml1[pml1index];

	pml1[pml1index] = 0;

	if(pageempty(&pml1[pml1index])){
		freeframe(pml2[pml2index]);
		pml2[pml2index] = 0;

		if(pageempty(&pml2[pml2index])){
			freeframe(pml3[pml3index]);
			pml3[pml3index] = 0;

			if(pageempty(&pml3[pml3index])){
				freeframe(pml4[pml4index]);
				pml4[pml4index] = 0;
			}
		}
	}

	invlpg((void *)vaddr);

	return frame;
}

void *mapkbreak(uint64_t frame, uint64_t flags){
	uint64_t ret = kbreak;

	if((int64_t)kbreak >= 0){
		panic("Out of kernel address space");
	}

	mappage(kbreak, frame, flags);
	kbreak += PAGE;

	return (void *)ret;
}

void *bumpkbreak(size_t size){
	size_t n = align(size, PAGE) / PAGE, ret = kbreak;

	while(n){
		mapkbreak(allocframe(), PRESENT | RW);
		n--;
	}

	return (void *)ret;
}

void printE820(void){
	E820Entry *entry = (E820Entry *)E820START;

	interruptsoff();
	kprintf("E820 memory map:\n");

	while(entry->type){
		kprintf("%X %X %u %u\n",
		entry->start, entry->size, entry->type, entry->acpi);
		entry++;
	}

	interruptson();
}
