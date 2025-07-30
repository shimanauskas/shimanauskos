void maplapics(void);
void initlapic(void);
void calibratelapic(void);
void registerlapic(size_t lapic, uint8_t lapicid);
void initcores(void);
void irqlapictimer(void);
void lapicsleep(size_t us);
void testlapictimer(void);
void listlapics(void);
