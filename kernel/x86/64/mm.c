#include <stddef.h>
#include <stdint.h>
#include <unistd.h>

#include <E820.h>
#include <align.h>
#include <asm.h>
#include <cpu.h>
#include <kprintf.h>
#include <mm.h>
#include <paging.h>
#include <panic.h>
#include <string.h>

#define ZEROPAGE 0xFFFFFFFF80008000

#define VADDRMASK 0xFFFFFFFFFFFF
#define PADDRMASK 0xFFFFFFFFFFFFF

#define USABLE 1

typedef struct {
	uint64_t start;
	uint64_t size;
	uint32_t type;
	uint32_t acpi;
} E820Entry;

static uint64_t *framestack = (uint64_t *)0xFFFFFFFF80000000;
static uint64_t framestackpage = (uint64_t)0xFFFFFFFF7FFFF000;

static uint64_t *pml1 = (uint64_t *)0xFFFF800000000000;
static uint64_t *pml2 = (uint64_t *)0xFFFF804000000000;
static uint64_t *pml3 = (uint64_t *)0xFFFF804020000000;
static uint64_t *pml4 = (uint64_t *)0xFFFF804020100000;

uint64_t kbreak = (uint64_t)ZEROPAGE + PAGE;

static uint64_t pml1index(uint64_t vaddr){
	return (vaddr & VADDRMASK) >> 12;
}

static uint64_t pml2index(uint64_t vaddr){
	return (vaddr & VADDRMASK) >> 21;
}

static uint64_t pml3index(uint64_t vaddr){
	return (vaddr & VADDRMASK) >> 30;
}

static uint64_t pml4index(uint64_t vaddr){
	return (vaddr & VADDRMASK) >> 39;
}

static int tableempty(uint64_t *entry){
	unsigned int n = PAGE / sizeof(*entry);

	entry = (uint64_t *)((uint64_t)entry & (uint64_t)~PAGEMASK);

	while(n){
		if(*entry & PRESENT){
			return 0;
		}

		entry++;
		n--;
	}

	return 1;
}

uint64_t allocframe(void){
	uint64_t frame;

	if(framestack >= (uint64_t *)0xFFFFFFFF80000000){
		panic("Out of memory");
	}

	if((uint64_t)framestack > framestackpage + PAGE){
		frame = unmappage(framestackpage);
		framestackpage += PAGE;
	}else{
		frame = *framestack;
		framestack++;
	}

	pml1[pml1index(ZEROPAGE)] = frame | PRESENT | RW;
	invlpg((void *)ZEROPAGE);
	memset((void *)ZEROPAGE, 0, PAGE);

	return frame;
}

void freeframe(uint64_t frame){
	frame &= PADDRMASK & ~PAGEMASK;

	if((uint64_t)framestack <= framestackpage){
		framestackpage -= PAGE;
		mappage(framestackpage, frame, PRESENT | RW);
	}else{
		framestack--;
		*framestack = frame;
	}
}

void initmm(void){
	E820Entry *entry = (E820Entry *)E820START;
	uint64_t frame, entryend;

	while(entry->type){
		if(entry->type == USABLE){
			if((entry->acpi & E820ACPIMASK) == E820ACPIUSABLE){
				frame = align(entry->start, PAGE);
				entryend = entry->start + entry->size;
				entryend &= (uint64_t)~PAGEMASK;

				while(frame < entryend){
					if(frame >= 0x100000){
						freeframe(frame);
					}

					frame += PAGE;
				}
			}
		}

		entry++;
	}
}

void *mappage(uint64_t vaddr, uint64_t paddr, uint64_t flags){
	if(!(pml4[pml4index(vaddr)] & PRESENT)){
		pml4[pml4index(vaddr)] = allocframe() | PRESENT | RW;
	}

	if(!(pml3[pml3index(vaddr)] & PRESENT)){
		pml3[pml3index(vaddr)] = allocframe() | PRESENT | RW;
	}

	if(!(pml2[pml2index(vaddr)] & PRESENT)){
		pml2[pml2index(vaddr)] = allocframe() | PRESENT | RW;
	}

	pml1[pml1index(vaddr)] = paddr | flags;

	return (void *)vaddr;
}

uint64_t unmappage(uint64_t vaddr){
	uint64_t frame = pml1[pml1index(vaddr)];

	pml1[pml1index(vaddr)] = 0;

	if(tableempty(&pml1[pml1index(vaddr)])){
		freeframe(pml2[pml2index(vaddr)]);
		pml2[pml2index(vaddr)] = 0;

		if(tableempty(&pml2[pml2index(vaddr)])){
			freeframe(pml3[pml3index(vaddr)]);
			pml3[pml3index(vaddr)] = 0;

			if(tableempty(&pml3[pml3index(vaddr)])){
				freeframe(pml4[pml4index(vaddr)]);
				pml4[pml4index(vaddr)] = 0;
			}
		}
	}

	invlpg((void *)vaddr);

	return frame;
}

void *mapkbreak(uint64_t frame, uint64_t flags){
	uint64_t ret = kbreak;

	if(align(kbreak, PAGE) == 0){
		panic("Out of kernel address space");
	}

	mappage(align(kbreak, PAGE), frame, flags);
	kbreak += PAGE;

	return (void *)ret;
}

uint64_t unmapkbreak(void){
	kbreak -= PAGE;

	return unmappage(align(kbreak, PAGE));
}

void *bumpkbreak(ssize_t size){
	size_t n;
	uint64_t newkbreak = kbreak + (uint64_t)size, ret = kbreak;

	if(size > 0){
		n = (align(newkbreak, PAGE) - align(kbreak, PAGE)) / PAGE;

		while(n){
			mapkbreak(allocframe(), PRESENT | RW);
			n--;
		}
	}

	if(size < 0){
		n = (align(kbreak, PAGE) - align(newkbreak, PAGE)) / PAGE;

		while(n){
			freeframe(unmapkbreak());
			n--;
		}
	}

	kbreak = newkbreak;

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

void testmm(void){
	uint64_t addr = 0x200000;

	while((uint64_t)framestack < 0xFFFFFFFF80000000){
		mappage(addr, allocframe(), PRESENT);
		addr += PAGE;
	}

	while(addr > 0x200000){
		addr -= PAGE;
		freeframe(unmappage(addr));
	}
}
