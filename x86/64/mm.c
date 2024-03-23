#include <types.h>
#include <align.h>
#include <string.h>
#include "cpu.h"
#include "hang.h"
#include "vga.h"

#define E820START 0x500
#define PAGE 0x1000
#define PRESENT 1
#define RW 2

struct e820entry{
	uint64_t start;
	uint64_t size;
	uint32_t type;
	uint32_t acpi;
};

extern char end[];

uint64_t *stack;
uint64_t *stackbottom;
uint64_t zeropage;
uint64_t kbreak;

uint64_t allocframe(void){
	stack--;

	if(stack < stackbottom){
		vgaprintf("Out of memory!\n");
		hang();
	}

	return *stack;
}

void freeframe(uint64_t frame){
	*stack = frame;
	stack++;
}

uint64_t mapzeropage(uint64_t vaddr, uint64_t paddr){
	uint64_t *pml1 = (uint64_t *)0xFFFFFF8000000000;
	uint64_t pml1index = (vaddr & 0xFFFFFFFFFFFF) >> 12;

	pml1[pml1index] = paddr | RW | PRESENT;
	invlpg((void *)vaddr);

	return vaddr;
}

uint64_t mappage(uint64_t vaddr, uint64_t paddr, uint16_t flags){
	uint64_t *pml4 = (uint64_t *)0xFFFFFFFFFFFFF000;
	uint64_t *pml3 = (uint64_t *)0xFFFFFFFFFFE00000;
	uint64_t *pml2 = (uint64_t *)0xFFFFFFFFC0000000;
	uint64_t *pml1 = (uint64_t *)0xFFFFFF8000000000;

	uint64_t pml4index = (vaddr & 0xFFFFFFFFFFFF) >> 39;
	uint64_t pml3index = (vaddr & 0xFFFFFFFFFFFF) >> 30; 
	uint64_t pml2index = (vaddr & 0xFFFFFFFFFFFF) >> 21;
	uint64_t pml1index = (vaddr & 0xFFFFFFFFFFFF) >> 12; 

	uint64_t tmp;

	if(!(pml4[pml4index] & PRESENT)){
		mapzeropage(zeropage, tmp = allocframe());
		memset((void *)zeropage, 0, PAGE);
		pml4[pml4index] = tmp | RW | PRESENT;
		invlpg(&pml3[pml3index]);
	}

	if(!(pml3[pml3index] & PRESENT)){
		mapzeropage(zeropage, tmp = allocframe());
		memset((void *)zeropage, 0, PAGE);
		pml3[pml3index] = tmp | RW | PRESENT;
		invlpg(&pml2[pml2index]);
	}

	if(!(pml2[pml2index] & PRESENT)){
		mapzeropage(zeropage, tmp = allocframe());
		memset((void *)zeropage, 0, PAGE);
		pml2[pml2index] = tmp | RW | PRESENT;
		invlpg(&pml1[pml1index]);
	}

	pml1[pml1index] = paddr | flags;
	invlpg((void *)vaddr);

	return vaddr;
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

void initmm(void){
	struct e820entry *e = (struct e820entry *)E820START;
	uint64_t frame;

	kbreak = align((size_t)end, PAGE);
	zeropage = kbreak;
	kbreak += PAGE;
	stackbottom = (uint64_t *)kbreak;
	stack = stackbottom;
	
	while(e->type){
		if(e->type == 1 && e->start < 0x100000){
			e->type = 2;
		}
		e++;
	}

	e = (struct e820entry *)E820START;

	while(e->type){
		if(e->type == 1){
			frame = e->start;
			while(frame < e->start + e->size){
				if(stack >= (uint64_t *)kbreak){
					mappage(kbreak, frame, RW | PRESENT);
					kbreak += PAGE;
				}else{
					freeframe(frame);
				}
				frame += PAGE;
			}
		}
		e++;
	}
}

void printe820(void){
	struct e820entry *e = (struct e820entry *)E820START;

	vgaprintf("E820 map:\n");

	while(e->type){
		vgaprintf("%X %X %X\n", e->start, e->size, e->type);
		e++;
	}
}
