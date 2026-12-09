extern char *idt;

void set_idt_gate(const void *isr, unsigned int n, uint8_t type_attr);
void init_idt(void);
