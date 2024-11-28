#include <stddef.h>
#include <stdint.h>
#include <stdarg.h>
#include <asm.h>
#include <vga.h>

void kprintf(const char *fmt, ...){
	va_list args;
	size_t i = 0;

	spinlock();
	va_start(args, fmt);

	while(fmt[i]){
		if(fmt[i] == '%'){
			i++;

			switch(fmt[i]){
			case 's':
				vgaprints(va_arg(args, char *));
				break;
			case 'u':
				vgaprintu(va_arg(args, size_t), 10);
				break;
			case 'X':
				vgaprints("0x");
				vgaprintu(va_arg(args, size_t), 16);
				break;
			}
		}else{
			vgaputchar(fmt[i]);
		}

		i++;
	}

	va_end(args);
	spinunlock();
}
