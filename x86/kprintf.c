#include <stddef.h>
#include <stdarg.h>
#include <vga.h>

void kprintf(const char *fmt, ...){
	va_list args;
	size_t i = 0;

	va_start(args, fmt);

	while(fmt[i]){
		if(fmt[i] == '%'){
			i++;

			switch(fmt[i]){
			case 'u':
				vgaprintu(va_arg(args, size_t), 10);
				break;
			case 'X':
				kprintf("0x");
				vgaprintu(va_arg(args, size_t), 16);
				break;
			}
		}else{
			vgaputchar(fmt[i]);
		}

		i++;
	}

	va_end(args);
}
