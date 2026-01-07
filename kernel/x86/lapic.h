void initlapic(void);
void initbsplapic(void);
void registerlapicid(uint8_t lapicid);
void initcores(void);
void isrlapictimer(void);
void lapicsleep(size_t us);
void isrlapicdefault(size_t n);
void isrlapicspurious(size_t n);
void listlapics(void);
