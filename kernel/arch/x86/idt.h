extern char *idt;

void set_idt_gate(void *isr, unsigned int n, uint8_t type);
void init_idt(void);
