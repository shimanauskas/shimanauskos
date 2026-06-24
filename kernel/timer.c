#include <stddef.h>

#include <timer.h>

void (*set_timer)(size_t us);
void (*wait)(void);

void sleep(size_t us){
	set_timer(us);
	wait();
}
