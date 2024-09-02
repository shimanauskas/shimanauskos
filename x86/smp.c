#include <stdint.h>
#include <kprintf.h>

uint8_t cpuids[256];
uint8_t cpus = 1;

void registercpu(uint8_t cpuid){
	int i = 0;

	while(i < cpus && cpuids[i] != cpuid){
		i++;
	}

	if(cpuids[i] == cpuid){
		return;
	}else{
		cpuids[cpus++] = cpuid;
	}
}

void listcpus(void){
	int i = 0;

	while(i < cpus){
		kprintf("CPUID: %u\n", cpuids[i++]);
	}
}
