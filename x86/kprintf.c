#include <stddef.h>
#include <stdarg.h>
#include <vga.h>

void kprintf(const char *fmt, ...){
	size_t i = 0;
	va_list args;

	va_start(args, fmt);

	while(fmt[i] != '\0'){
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
