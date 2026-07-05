extern uint64_t lapic_frame;
extern uint8_t ap_ready;

void register_lapic_id(uint8_t lapicid);
void init_ap_lapic(void);
void init_bsp_lapic(void);
uint8_t lapic_id(void);
void lapic_ack(void);
void irq_lapic_timer(void);
void init_aps(void);
void wait_for_ap_go_ahead(void);
