#include <stdarg.h>
#include <stddef.h>

#include <kprintf.h>
#include <spinlock.h>

#include <platform/pc/vga.h>

static char lock;

static void print_str(const char *str){
	while(*str){
		vga_print_char(*str);
		str++;
	}
}

static void print_unsigned(size_t val, size_t radix){
	char digits[] = "0123456789ABCDEF";
	size_t quotient = val / radix;

	if(quotient){
		print_unsigned(quotient, radix);
	}

	vga_print_char(digits[val % radix]);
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
				print_str(va_arg(args, char *));

				break;
			case 'u':
				print_unsigned(va_arg(args, size_t), 10);

				break;
			case 'X':
				print_str("0x");
				print_unsigned(va_arg(args, size_t), 16);
			}
		}else{
			vga_print_char(*fmt);
		}

		fmt++;
	}

	release(&lock);

	va_end(args);
}
