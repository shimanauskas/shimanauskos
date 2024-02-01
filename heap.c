#include <stddef.h>
#include <stdint.h>
#include "align.h"
#include "cpu.h"
#include "vga.h"
#include "vmm.h"

#define FREE 0
#define USED 1

struct chunk{
	struct chunk *next, *prev;
	size_t state;
	size_t size;
};

static struct chunk *head;

void initheap(void){
	head = (struct chunk *)bumpkbreak(sizeof(struct chunk));
	head->prev = 0;
	head->next = 0;
	head->state = FREE;
	head->size = sizeof(struct chunk);
}

void *kmalloc(size_t size){
	struct chunk *curr, *next;
	size_t alloc;

	curr = head;
	size = align(size, sizeof(struct chunk));
	alloc = size + sizeof(struct chunk) * 2;

	while(curr->next && (curr->state || curr->size < size)){
		curr = curr->next;
	}

	if(curr->next == 0 && curr->size < alloc){
		bumpkbreak(alloc);
		curr->size += alloc;
	}

	if(curr->size >= alloc){
		next = (struct chunk *)((char *)(curr + 1) + size);
		next->state = FREE;
		next->size = curr->size - size - sizeof(struct chunk);
		next->prev = curr;
		next->next = curr->next;

		if(curr->next){
			curr->next->prev = next;
		}

		curr->next = next;
		curr->size = size;
	}

	curr->state = USED;

	return ++curr;
}

void kfree(void *ptr){
	struct chunk *curr, *next, *prev;

	curr = (struct chunk *)ptr;
	curr--;
	next = curr->next;
	prev = curr->prev;
	curr->state = FREE;

	if(next && next->state == FREE){
		curr->size += next->size + sizeof(struct chunk);

		if(next->next){
			next->next->prev = curr;
		}

		curr->next = next->next;
		next = next->next;
	}

	if(prev && prev->state == FREE){
		prev->size += curr->size + sizeof(struct chunk);
		prev->next = next;

		if(next){
			next->prev = prev;
		}
	}
}

void testheap(void){
	void *ptr0, *ptr1, *ptr2, *ptr3, *ptr4, *ptr5, *ptr6, *ptr7;

	vgaprintf("Testing heap... ");

	ptr0 = kmalloc(0x10000);
	ptr1 = kmalloc(0x10000);
	ptr2 = kmalloc(0x10000);
	ptr3 = kmalloc(0x10000);
	ptr4 = kmalloc(0x10000);
	ptr5 = kmalloc(0x10000);
	ptr6 = kmalloc(0x10000);
	ptr7 = kmalloc(0x10000);

	kfree(ptr0);
	kfree(ptr2);
	kfree(ptr4);
	kfree(ptr6);

	kfree(ptr1);
	kfree(ptr3);
	kfree(ptr5);
	kfree(ptr7);

	ptr1 = kmalloc(0xA0000);

	while(ptr0 != ptr1){
		halt();
	}

	kfree(ptr1);

	vgaprintf("OK\n");
}
