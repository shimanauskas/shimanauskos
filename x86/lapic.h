#define EOI (0xB0 / 4)
#define TIMERVECTOR (0x320 / 4)
#define TIMERCOUNT (0x380 / 4)

void initlapic(void);
void intlapictimer(void);
void testlapictimer(void);
