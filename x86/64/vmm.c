#include <types.h>
#include <align.h>
#include <string.h>
#include "cpu.h"
#include "paging.h"
#include "pmm.h"

extern char end[];

char *kbreak;
char *zeropage;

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
		mapzeropage((uint64_t)zeropage, tmp = allocframe());
		memset(zeropage, 0, PAGE);
		pml4[pml4index] = tmp | RW | PRESENT;
		invlpg(&pml3[pml3index]);
	}

	if(!(pml3[pml3index] & PRESENT)){
		mapzeropage((uint64_t)zeropage, tmp = allocframe());
		memset(zeropage, 0, PAGE);
		pml3[pml3index] = tmp | RW | PRESENT;
		invlpg(&pml2[pml2index]);
	}

	if(!(pml2[pml2index] & PRESENT)){
		mapzeropage((uint64_t)zeropage, tmp = allocframe());
		memset(zeropage, 0, PAGE);
		pml2[pml2index] = tmp | RW | PRESENT;
		invlpg(&pml1[pml1index]);
	}

	pml1[pml1index] = paddr | flags;
	invlpg((void *)vaddr);

	return vaddr;
}

void *bumpkbreak(uint64_t size){
	uint64_t vaddr = align((size_t)kbreak, PAGE);
	uint64_t i = align(size - (vaddr - (size_t)kbreak), PAGE) / PAGE;
	char *ret = kbreak;

	while(i--){
		mappage(vaddr, allocframe(), RW | PRESENT);
		vaddr += PAGE;	
	}

	kbreak += size;

	return ret;
}

void initvmm(void){
	kbreak = (char *)align((size_t)end, PAGE);
	zeropage = kbreak;
	kbreak += PAGE;
}
