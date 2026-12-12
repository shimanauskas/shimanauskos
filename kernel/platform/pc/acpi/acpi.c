#include <stddef.h>
#include <stdint.h>

#include <checksum.h>
#include <panic.h>

#include <arch/x86/mm.h>

#include <platform/pc/acpi/acpi.h>
#include <platform/pc/acpi/madt.h>
#include <platform/pc/boot.h>

#define SIG_RSDT 0x54445352
#define SIG_XSDT 0x54445358
#define SIG_APIC 0x43495041

static void *map_sdt(uint64_t sdt_paddr){
	const SDTHeader *sdt = (SDTHeader *)(kbreak + (sdt_paddr & PAGE_MASK));

	while(kbreak < (size_t)sdt + sizeof(SDTHeader)){
		map_kbreak(sdt_paddr, PAGE_PRESENT);
		sdt_paddr += PAGE_SIZE;
	}

	if(sdt->size < sizeof(SDTHeader)){
		panic("SDT size incorrect");
	}

	while(kbreak < (size_t)sdt + sdt->size){
		map_kbreak(sdt_paddr, PAGE_PRESENT);
		sdt_paddr += PAGE_SIZE;
	}

	if(checksum(sdt, sdt->size) != 0){
		panic("SDT checksum not valid");
	}

	return (void *)sdt;
}

static void handle_sdts(uint64_t sdt_paddr){
	const SDTHeader *sdt = (SDTHeader *)map_sdt(sdt_paddr);

	switch(sdt->sig){
	case SIG_APIC:
		handle_madt((void *)sdt);

		break;

	// Here we could handle other SDTs as well.

	}
}

static void handle_rsdt(const SDTHeader *rsdt){
	const uint32_t *sdts = (uint32_t *)((size_t)rsdt + sizeof(SDTHeader));
	unsigned int n = (rsdt->size - (unsigned int)sizeof(SDTHeader)) / 4;

	if(rsdt->sig != SIG_RSDT){
		panic("RSDT signature not valid");
	}

	while(n){
		handle_sdts(*sdts);
		sdts++;
		n--;
	}
}

static void handle_xsdt(const SDTHeader *xsdt){
	const uint64_t *sdts = (uint64_t *)((size_t)xsdt + sizeof(SDTHeader));
	unsigned int n = (xsdt->size - (unsigned int)sizeof(SDTHeader)) / 8;

	if(xsdt->sig != SIG_XSDT){
		panic("XSDT signature not valid");
	}

	while(n){
		handle_sdts(*sdts);
		sdts++;
		n--;
	}
}

void parse_acpi(void){
	const RSDP *rsdp;
	const XSDP *xsdp;
	const size_t old_kbreak = kbreak;

	if(!(rsdp = find_rsdp())){
		panic("RSDP/XSDP not found");
	}

	if(rsdp->revision < 2){
		handle_rsdt(map_sdt(rsdp->rsdt));
	}else{
		xsdp = (XSDP *)rsdp;
		handle_xsdt(map_sdt(xsdp->xsdt));
	}

	while(old_kbreak < kbreak){
		unmap_kbreak();
	}
}
