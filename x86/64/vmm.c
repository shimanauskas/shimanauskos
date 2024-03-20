#include <stddef.h>
#include <stdint.h>
#include "../../align.h"
#include "../../string.h"
#include "cpu.h"
#include "paging.h"
#include "pmm.h"

char *kbreak;

uint64_t mappage(uint64_t vaddr, uint64_t paddr, uint16_t flags){
	uint64_t *pml4 = (uint64_t *)0xFFFFFFFFFFFFF000;
	uint64_t *pml3 = (uint64_t *)0xFFFFFFFFFFE00000;
	uint64_t *pml2 = (uint64_t *)0xFFFFFFFFC0000000;
	uint64_t *pml1 = (uint64_t *)0xFFFFFF8000000000;

	uint64_t pml4index = (vaddr & 0xFFFFFFFFFFFF) >> 39;
	uint64_t pml3index = (vaddr & 0xFFFFFFFFFFFF) >> 30; 
	uint64_t pml2index = (vaddr & 0xFFFFFFFFFFFF) >> 21;
	uint64_t pml1index = (vaddr & 0xFFFFFFFFFFFF) >> 12; 

	if(!(pml4[pml4index] & PRESENT)){
		pml4[pml4index] = allocframe() | RW | PRESENT;
		invlpg(&pml3[pml3index]);
		memset(&pml3[pml3index], 0, PAGE);
	}

	if(!(pml3[pml3index] & PRESENT)){
		pml3[pml3index] = allocframe() | RW | PRESENT;
		invlpg(&pml2[pml2index]);
		memset(&pml2[pml2index], 0, PAGE);
	}

	if(!(pml2[pml2index] & PRESENT)){
		pml2[pml2index] = allocframe() | RW | PRESENT;
		invlpg(&pml1[pml1index]);
		memset(&pml1[pml1index], 0, PAGE);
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
