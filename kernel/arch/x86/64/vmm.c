#include <stddef.h>
#include <stdint.h>

#include <align.h>
#include <panic.h>

#include <arch/x86/cpu.h>
#include <arch/x86/paging.h>
#include <arch/x86/pmm.h>
#include <arch/x86/vmm.h>

#define VADDR_MASK 0xFFFFFFFFFFFF

static uint64_t *pml1 = (uint64_t *)0xFFFF800000000000;
static uint64_t *pml2 = (uint64_t *)0xFFFF804000000000;
static uint64_t *pml3 = (uint64_t *)0xFFFF804020000000;
static uint64_t *pml4 = (uint64_t *)0xFFFF804020100000;

uint64_t kbreak = (uint64_t)zero_page + PAGE_SIZE;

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

static int table_empty(const uint64_t *vaddr){
	const uint64_t *entry;
	unsigned int n = PAGE_SIZE / sizeof(*entry);

	entry = (uint64_t *)align_down((size_t)vaddr, PAGE_SIZE);

	while(n){
		if(*entry & PAGE_PRESENT){
			return 0;
		}

		entry++;
		n--;
	}

	return 1;
}

void *map_page(uint64_t vaddr, uint64_t paddr, uint64_t flags){
	if(!(pml4[pml4_index(vaddr)] & PAGE_PRESENT)){
		pml4[pml4_index(vaddr)] = alloc_frame() | PAGE_PRESENT_RW;
	}

	if(!(pml3[pml3_index(vaddr)] & PAGE_PRESENT)){
		pml3[pml3_index(vaddr)] = alloc_frame() | PAGE_PRESENT_RW;
	}

	if(!(pml2[pml2_index(vaddr)] & PAGE_PRESENT)){
		pml2[pml2_index(vaddr)] = alloc_frame() | PAGE_PRESENT_RW;
	}

	pml1[pml1_index(vaddr)] = align_down(paddr, PAGE_SIZE) | flags;

	return (void *)vaddr;
}

uint64_t unmap_page(uint64_t vaddr){
	const uint64_t frame = pml1[pml1_index(vaddr)];

	pml1[pml1_index(vaddr)] = 0;
	invalidate_page((void *)vaddr);

	if(table_empty(&pml1[pml1_index(vaddr)])){
		free_frame(pml2[pml2_index(vaddr)]);
		pml2[pml2_index(vaddr)] = 0;
		invalidate_page(&pml1[pml1_index(vaddr)]);

		if(table_empty(&pml2[pml2_index(vaddr)])){
			free_frame(pml3[pml3_index(vaddr)]);
			pml3[pml3_index(vaddr)] = 0;
			invalidate_page(&pml2[pml2_index(vaddr)]);

			if(table_empty(&pml3[pml3_index(vaddr)])){
				free_frame(pml4[pml4_index(vaddr)]);
				pml4[pml4_index(vaddr)] = 0;
				invalidate_page(&pml3[pml3_index(vaddr)]);
			}
		}
	}

	return frame;
}

void *map_kbreak(uint64_t frame, uint64_t flags){
	const uint64_t ret = kbreak;

	if(kbreak == 0){
		panic("Out of kernel address space");
	}

	map_page(kbreak, frame, flags);
	kbreak += PAGE_SIZE;

	return (void *)ret;
}

uint64_t unmap_kbreak(void){
	kbreak -= PAGE_SIZE;

	return unmap_page(kbreak);
}

void change_page_permissions(const void *vaddr, uint64_t flags){
	const uint64_t entry = pml1[pml1_index((uint64_t)vaddr)];

	pml1[pml1_index((uint64_t)vaddr)] = align_down(entry, PAGE_SIZE);
	pml1[pml1_index((uint64_t)vaddr)] |= flags;
	invalidate_page(vaddr);
}
