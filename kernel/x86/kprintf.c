#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

#include <kprintf.h>
#include <spinlock.h>
#include <vga.h>

static size_t lock;

static void kprints(const char *str){
	while(*str){
		vga_putchar(*str);
		str++;
	}
}

static void kprintu(size_t val, size_t radix){
	char digits[] = "0123456789ABCDEF";
	size_t quotient = val / radix;

	if(quotient){
		kprintu(quotient, radix);
	}

	vga_putchar(digits[val % radix]);
}

void kprintf(const char *fmt, ...){
	va_list args;

	va_start(args, fmt);
	acquire(&lock);

	while(*fmt){
		if(*fmt == '%'){
			fmt++;

			switch(*fmt){
			case 's':
				kprints(va_arg(args, char *));
				break;
			case 'u':
				kprintu(va_arg(args, size_t), 10);
				break;
			case 'X':
				kprints("0x");
				kprintu(va_arg(args, size_t), 16);
			}
		}else{
			vga_putchar(*fmt);
		}

		fmt++;
	}

	release(&lock);
	va_end(args);
}
