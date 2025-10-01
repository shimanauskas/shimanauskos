#include <stddef.h>
#include <stdint.h>
#include <align.h>
#include <asm.h>
#include <heap.h>
#include <kprintf.h>
#include <mm.h>
#include <string.h>

#define FREE 0
#define USED 1

struct chunk{
	struct chunk *next, *prev;
	size_t state, size;
};

static struct chunk *head;

void initheap(void){
	head = (struct chunk *)bumpkbreak(sizeof(struct chunk));
	memset(head, 0, sizeof(struct chunk));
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

	return (char *)curr + sizeof(struct chunk);
}

void kfree(void *ptr){
	struct chunk *curr, *next, *prev;

	curr = (struct chunk *)((size_t)ptr - sizeof(struct chunk));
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
	void *ptr[4];

	kprintf("Testing heap... ");

	ptr[0] = kmalloc(0x10000);
	ptr[1] = kmalloc(0x10000);
	ptr[2] = kmalloc(0x10000);
	ptr[3] = kmalloc(0x10000);

	kfree(ptr[0]);
	kfree(ptr[2]);
	kfree(ptr[1]);
	kfree(ptr[3]);

	ptr[1] = kmalloc(0x80000);

	if(ptr[0] != ptr[1]){
		hang();
	}

	kfree(ptr[1]);
	kprintf("OK\n");
}
