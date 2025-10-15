#include <stddef.h>
#include <stdint.h>
#include <stdarg.h>
#include <kprintf.h>
#include <spinlock.h>
#include <vga.h>

static size_t lock;

void kprintf(const char *fmt, ...){
	va_list args;

	va_start(args, fmt);
	spinlock(&lock);

	while(*fmt){
		if(*fmt == '%'){
			fmt++;

			switch(*fmt){
			case 's':
				vgaprints(va_arg(args, char *));
				break;
			case 'u':
				vgaprintu(va_arg(args, size_t), 10);
				break;
			case 'X':
				vgaprints("0x");
				vgaprintu(va_arg(args, size_t), 16);
			}
		}else{
			vgaputchar(*fmt);
		}

		fmt++;
	}

	spinunlock(&lock);
	va_end(args);
}
