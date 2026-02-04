void setplapic(uint64_t frame);
void registerlapicid(uint8_t lapicid);
void initlapic(void);
void initbsplapic(void);
void initcores(void);
void isrlapictimer(void);
void isrlapicdefault(void);
void lapicsleep(size_t us);
void listlapics(void);
