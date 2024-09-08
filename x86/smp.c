#include <stdint.h>
#include <asm.h>
#include <kprintf.h>

uint8_t lapicids[256];
uint8_t lapics = 1;

void initlapictable(void){
	lapicids[0] = currentlapicid();
}

void registerlapic(uint8_t lapicid){
	int i = 0;

	while(i < lapics && lapicids[i] != lapicid){
		i++;
	}

	if(i < lapics){
		return;
	}

	if(lapicids[i] != lapicid || lapicid != currentlapicid()){
		lapicids[lapics++] = lapicid;
	}
}

void listlapics(void){
	int i = 0;

	while(i < lapics){
		kprintf("Local APIC ID: %u\n", lapicids[i++]);
	}
}
