void hang(void);
void pause(void);
uint8_t currlapicid(void);
void interruptson(void);
void interruptsoff(void);
void invlpg(void *vaddr);
void outb(uint16_t port, uint8_t val);
void spinlock(size_t *lock);
void spinunlock(size_t *lock);
