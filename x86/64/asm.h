void hang(void);
void halt(void);
uint8_t currlapicid(void);
void invlpg(void *vaddr);
void outb(uint16_t port, uint8_t val);
void spinlock(void);
void spinunlock(void);
void trampoline(void);
void trampolineend(void);
