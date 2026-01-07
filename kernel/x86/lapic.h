void registerlapicid(uint8_t lapicid);
void initlapic(void);
void initbsplapic(void);
void initcores(void);
void isrlapictimer(void);
void isrlapicdefault(size_t n);
void isrlapicspurious(size_t n);
void lapicsleep(size_t us);
void listlapics(void);
