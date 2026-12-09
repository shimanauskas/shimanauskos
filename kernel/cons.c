#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

#include <cons.h>
#include <spinlock.h>
#include <string.h>

static unsigned int x, y;
static char lock;

CONS cons;

void (*draw_char)(char c, unsigned int x, unsigned int y);

static unsigned int line_len(unsigned int n){
	return (unsigned int)strnlen(&cons.buf[cons.width * n], cons.width);
}

static void newline(void){
	unsigned int i = 0, j;
	char c;

	x = 0;
	y++;

	if(y >= cons.height){
		while(i < cons.height){
			j = line_len(i);

			while(j){
				draw_char(0, j, i);
				j--;
			}

			i++;

			if(i < cons.height){
				while(j < line_len(i)){
					c = cons.buf[cons.width * i + j];
					draw_char(c, j, i - 1);
					j++;
				}
			}
		}

		y = cons.height - 1;
		memcpy(cons.buf, &cons.buf[cons.width], cons.width * y);
		memset(&cons.buf[cons.width * y], 0, line_len(y));
	}
}

static void print_char(char c){
	draw_char(0, x, y);

	if(c == '\n'){
		newline();
	}else{
		draw_char(cons.buf[cons.width * y + x] = c, x, y);
		x++;

		if(x >= cons.width){
			newline();
		}
	}

	draw_char((char)219, x, y);
}

static void print_str(const char *str){
	while(*str){
		print_char(*str);
		str++;
	}
}

static void print_unsigned(size_t val, size_t radix){
	const char digits[] = "0123456789ABCDEF";
	const size_t quotient = val / radix;

	if(quotient){
		print_unsigned(quotient, radix);
	}

	print_char(digits[val % radix]);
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
			print_char(*fmt);
		}

		fmt++;
	}

	release(&lock);

	va_end(args);
}
