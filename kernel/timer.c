#include <stddef.h>

#include <timer.h>

void (*set_timer)(size_t useconds);
void (*wait)(void);

void sleep(size_t useconds){
	set_timer(useconds);
	wait();
}
