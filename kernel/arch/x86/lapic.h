#define LAPIC_EOI (0xB0 / 4)

extern unsigned int lapics;
extern uint8_t lapic_ids[256];
extern volatile uint32_t *lapic;
extern uint64_t lapic_frame;
extern volatile uint8_t ticks[256], ap_started[256], ap_init_done;

void init_ap_lapic(void);
void init_bsp_lapic(void);
uint8_t lapic_id(void);
void init_aps(void);
