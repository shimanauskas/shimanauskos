#include "cpu.h"

void hang(void){
	while(1){
		halt();
	}
}
