void isr_common(size_t n);
void isr_error_code(size_t n, size_t error_code);
void isr_page_fault(size_t error_code, size_t addr);
void isr_spurious(size_t n);
