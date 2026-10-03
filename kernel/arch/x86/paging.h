#define PAGE_PRESENT 1
#define PAGE_RW (1 << 1)
#define PAGE_WT (1 << 3)
#define PAGE_CD (1 << 4)
#define PAGE_PAT (1 << 7)

#define PAGE_PRESENT_RW (PAGE_PRESENT | PAGE_RW)
#define PAGE_UC (PAGE_WT | PAGE_CD)
#define PAGE_WC (PAGE_WT | PAGE_CD | PAGE_PAT)

#define PAGE_SIZE 0x1000

#define PAGE_MASK (PAGE_SIZE - 1)
