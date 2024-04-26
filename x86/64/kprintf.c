#include <stdint.h>
#include <stdarg.h>
#include "vga.h"

void kprintf(char *fmt, ...){
	uint64_t i = 0;
	va_list args;

	va_start(args, fmt);

	while(fmt[i] != '\0'){
		if(fmt[i] == '%'){
			i++;
			switch(fmt[i]){
			case 'u':
				vgaprintu(va_arg(args, uint64_t), 10);
				break;
			case 'X':
				kprintf("0x");
				vgaprintu(va_arg(args, uint64_t), 16);
				break;
			}
		}else{
			vgaputchar(fmt[i]);
		}
		i++;
	}

	va_end(args);
}
