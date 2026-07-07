extern char *idt;

void set_idt_entry(void *addr, uint8_t flags, unsigned int n);
void init_idt(void);
