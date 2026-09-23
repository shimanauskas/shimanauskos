extern char *idt;

void set_idt_gate(void *isr, uint8_t type, unsigned int n);
void init_idt(void);
