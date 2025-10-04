#include <stddef.h>
#include <stdint.h>
#include <align.h>
#include <asm.h>
#include <kprintf.h>
#include <mm.h>
#include <string.h>

#define E820START 0x500
#define USABLE 1
#define RESERVED 2

struct E820entry{
	uint64_t start, size;
	uint32_t type, acpi;
};

uint64_t kbreak = (uint64_t)0xFFFFFFFF80009000;
static uint64_t zeropage = (uint64_t)0xFFFFFFFF80008000;
static uint64_t *stack = (uint64_t *)0xFFFFFFFF80009000;
static uint64_t *stackbottom = (uint64_t *)0xFFFFFFFF80009000;

void initmm(void){
	struct E820entry *entry = (struct E820entry *)E820START;
	uint64_t frame;

	while(entry->type){
		if(entry->type == USABLE && entry->start < 0x100000){
			entry->type = RESERVED;
		}

		entry++;
	}

	entry = (struct E820entry *)E820START;

	while(entry->type){
		if(entry->type == USABLE){
			frame = entry->start;

			while(frame < entry->start + entry->size){
				if((uint64_t)stack == kbreak){
					mappage(kbreak, frame, RW | PRESENT);
					kbreak += PAGE;
				}else{
					freeframe(frame);
				}

				frame += PAGE;
			}
		}

		entry++;
	}
}

uint64_t allocframe(void){
	stack--;

	if(stack < stackbottom){
		kprintf("Out of memory\n");
		hang();
	}

	return *stack;
}

void freeframe(uint64_t frame){
	*stack = frame;
	stack++;
}

static void *mapzeropage(uint64_t vaddr, uint64_t paddr){
	uint64_t *pml1 = (uint64_t *)0xFFFF800000000000;
	uint64_t pml1index = (vaddr & 0xFFFFFFFFFFFF) >> 12;

	pml1[pml1index] = paddr | RW | PRESENT;
	invlpg((void *)vaddr);
	memset((void *)vaddr, 0, PAGE);

	return (void *)vaddr;
}

void *mappage(uint64_t vaddr, uint64_t paddr, uint16_t flags){
	uint64_t *pml4 = (uint64_t *)0xFFFF804020100000;
	uint64_t *pml3 = (uint64_t *)0xFFFF804020000000;
	uint64_t *pml2 = (uint64_t *)0xFFFF804000000000;
	uint64_t *pml1 = (uint64_t *)0xFFFF800000000000;

	uint64_t pml4index = (vaddr & 0xFFFFFFFFFFFF) >> 39;
	uint64_t pml3index = (vaddr & 0xFFFFFFFFFFFF) >> 30; 
	uint64_t pml2index = (vaddr & 0xFFFFFFFFFFFF) >> 21;
	uint64_t pml1index = (vaddr & 0xFFFFFFFFFFFF) >> 12; 

	uint64_t tmp;

	if(!(pml4[pml4index] & PRESENT)){
		mapzeropage(zeropage, tmp = allocframe());
		pml4[pml4index] = tmp | RW | PRESENT;
	}

	if(!(pml3[pml3index] & PRESENT)){
		mapzeropage(zeropage, tmp = allocframe());
		pml3[pml3index] = tmp | RW | PRESENT;
	}

	if(!(pml2[pml2index] & PRESENT)){
		mapzeropage(zeropage, tmp = allocframe());
		pml2[pml2index] = tmp | RW | PRESENT;
	}

	pml1[pml1index] = paddr | flags;

	return (void *)vaddr;
}

static uint64_t pageempty(uint64_t addr){
	uint64_t i = 0, present = 0;
	uint64_t *page = (uint64_t *)(addr & (uint64_t)-PAGE);

	while(i < 512){
		present |= page[i] & PRESENT;
		i++;
	}

	return !present;
}

uint64_t unmappage(uint64_t vaddr){
	uint64_t *pml4 = (uint64_t *)0xFFFF804020100000;
	uint64_t *pml3 = (uint64_t *)0xFFFF804020000000;
	uint64_t *pml2 = (uint64_t *)0xFFFF804000000000;
	uint64_t *pml1 = (uint64_t *)0xFFFF800000000000;

	uint64_t pml4index = (vaddr & 0xFFFFFFFFFFFF) >> 39;
	uint64_t pml3index = (vaddr & 0xFFFFFFFFFFFF) >> 30;
	uint64_t pml2index = (vaddr & 0xFFFFFFFFFFFF) >> 21;
	uint64_t pml1index = (vaddr & 0xFFFFFFFFFFFF) >> 12;

	uint64_t ret = pml1[pml1index] & 0xFFFFFFFFFF000;

	pml1[pml1index] = 0;

	if(pageempty((uint64_t)&pml1[pml1index])){
		freeframe(pml2[pml2index] & 0xFFFFFFFFFF000);
		pml2[pml2index] = 0;

		if(pageempty((uint64_t)&pml2[pml2index])){
			freeframe(pml3[pml3index] & 0xFFFFFFFFFF000);
			pml3[pml3index] = 0;

			if(pageempty((uint64_t)&pml3[pml3index])){
				freeframe(pml4[pml4index] & 0xFFFFFFFFFF000);
				pml4[pml4index] = 0;
			}
		}
	}

	invlpg((uint64_t *)vaddr);

	return ret;
}

void *bumpkbreak(uint64_t size){
	uint64_t vaddr = align(kbreak, PAGE);
	uint64_t i = align(size - (vaddr - kbreak), PAGE) / PAGE;
	char *ret = (char *)kbreak;

	while(i--){
		mappage(vaddr, allocframe(), RW | PRESENT);
		vaddr += PAGE;	
	}

	kbreak += size;

	return ret;
}

void printE820(void){
	struct E820entry *entry = (struct E820entry *)E820START;

	kprintf("E820 map:\n");

	while(entry->type){
		kprintf("%X %X %u\n", entry->start, entry->size, entry->type);
		entry++;
	}
}
