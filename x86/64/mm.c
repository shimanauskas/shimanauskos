#include <stddef.h>
#include <stdint.h>
#include <E820.h>
#include <align.h>
#include <asm.h>
#include <kprintf.h>
#include <mm.h>
#include <panic.h>
#include <string.h>

#define USABLE 1
#define RESERVED 2

#define ZEROPAGE 0xFFFFFFFF80008000

struct E820entry{
	uint64_t start, size;
	uint32_t type, acpi;
};

uint64_t kbreak = (uint64_t)0xFFFFFFFF80009000;
static uint64_t *stack = (uint64_t *)0xFFFFFFFF80000000;
static char *stackbottom = (char *)0xFFFFFFFF7FFFF000;

static uint64_t *pml1 = (uint64_t *)0xFFFF800000000000;
static uint64_t *pml2 = (uint64_t *)0xFFFF804000000000;
static uint64_t *pml3 = (uint64_t *)0xFFFF804020000000;
static uint64_t *pml4 = (uint64_t *)0xFFFF804020100000;

void initmm(void){
	struct E820entry *e = (struct E820entry *)E820START;
	uint64_t frame, end;

	while(e->type){
		if(e->type == USABLE && e->start < 0x100000){
			e->type = RESERVED;
		}

		e++;
	}

	e = (struct E820entry *)E820START;

	while(e->type){
		if(e->type == USABLE){
			frame = align(e->start, PAGE);
			end = (e->start + e->size) & (uint64_t)-PAGE;

			while(frame < end){
				freeframe(frame);
				frame += PAGE;
			}
		}

		e++;
	}
}

uint64_t allocframe(void){
	uint64_t frame;

	if((char *)stack > stackbottom + PAGE){
		frame = unmappage((uint64_t)stackbottom);
		stackbottom += PAGE;
	}else{
		if(stack >= (uint64_t *)0xFFFFFFFF80000000){
			panic("Out of memory");
		}

		frame = *stack;
		stack++;
	}

	return frame;
}

void freeframe(uint64_t frame){
	frame &= 0xFFFFFFFFFF000;

	if((char *)stack <= stackbottom){
		stackbottom -= PAGE;
		mappage((uint64_t)stackbottom, frame, RW | PRESENT);
	}else{
		stack--;
		*stack = frame;
	}
}

static void mapzeropage(uint64_t paddr){
	uint64_t pml1index = (ZEROPAGE & 0xFFFFFFFFFFFF) >> 12;

	pml1[pml1index] = paddr | RW | PRESENT;
	invlpg((void *)ZEROPAGE);
	memset((void *)ZEROPAGE, 0, PAGE);
}

void *mappage(uint64_t vaddr, uint64_t paddr, uint64_t flags){
	uint64_t pml1index = (vaddr & 0xFFFFFFFFFFFF) >> 12;
	uint64_t pml2index = (vaddr & 0xFFFFFFFFFFFF) >> 21;
	uint64_t pml3index = (vaddr & 0xFFFFFFFFFFFF) >> 30;
	uint64_t pml4index = (vaddr & 0xFFFFFFFFFFFF) >> 39;

	uint64_t frame;

	if(!(pml4[pml4index] & PRESENT)){
		mapzeropage(frame = allocframe());
		pml4[pml4index] = frame | RW | PRESENT;
	}

	if(!(pml3[pml3index] & PRESENT)){
		mapzeropage(frame = allocframe());
		pml3[pml3index] = frame | RW | PRESENT;
	}

	if(!(pml2[pml2index] & PRESENT)){
		mapzeropage(frame = allocframe());
		pml2[pml2index] = frame | RW | PRESENT;
	}

	pml1[pml1index] = paddr | flags;

	return (void *)vaddr;
}

static uint64_t pageempty(uint64_t *page){
	uint64_t i = 0, present = 0;

	page = (uint64_t *)((int64_t)page & -PAGE);

	while(i < 512){
		present |= page[i] & PRESENT;
		i++;
	}

	return !present;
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

void *bumpkbreak(uint64_t size){
	uint64_t vaddr = align(kbreak, PAGE);
	uint64_t n = align(size - (vaddr - kbreak), PAGE) / PAGE;
	char *ret = (char *)kbreak;

	while(n){
		mappage(vaddr, allocframe(), RW | PRESENT);
		vaddr += PAGE;	
		n--;
	}

	kbreak += size;

	return ret;
}

void printE820(void){
	struct E820entry *e = (struct E820entry *)E820START;

	interruptsoff();
	kprintf("E820 map:\n");

	while(e->type){
		kprintf("%X %X %u\n", e->start, e->size, e->type);
		e++;
	}

	interruptson();
}
