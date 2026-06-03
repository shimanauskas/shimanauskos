#include <E820.h>
#include <ps2.h>

.include "dap.S"

.set LOADER_PADDR, 0x7E00
.set BOOTABLE, 0x80

.macro PARTITION flag, type, start, len
	.byte \flag
	.skip 3
	.byte \type
	.skip 3
	.long \start
	.long \len
.endm

.global _start

.code16

_start:
	ljmp $0, $boot

. = 11

.skip 79 # Space for a full DOS 7.1 Extended BIOS Parameter Block for FAT32.

boot:
	xorw %ax, %ax
	movw %ax, %ds
	movw %ax, %es
	movw %ax, %ss
	movw $0x7C00, %sp

	pushw %dx # Save boot drive number.

# Enable A20.

	call check_a20
	testb $1, %al

	jnz 0f

	movw $0x2401, %ax
	int $0x15

	call poll_a20
	testb $1, %al

	jnz 0f

	call flush_ps2_input
	movb $DISABLE_PS2_KEYBOARD, %al
	outb %al, $PS2_CMD_PORT

	call flush_ps2_input
	movb $READ_PS2_OUTPUT_PORT, %al
	outb %al, $PS2_CMD_PORT

	call wait_for_ps2_output
	inb $PS2_DATA_PORT, %al

	pushw %ax

	call flush_ps2_input
	movb $WRITE_PS2_OUTPUT_PORT, %al
	outb %al, $PS2_CMD_PORT

	popw %ax

	call flush_ps2_input
	orb $ENABLE_A20, %al
	outb %al, $PS2_DATA_PORT

	call flush_ps2_input
	movb $ENABLE_PS2_KEYBOARD, %al
	outb %al, $PS2_CMD_PORT

	call flush_ps2_input

	call poll_a20
	testb $1, %al
	movw $msg_a20, %si

	jz panic

0:

# Load loader.

	movb $0x42, %ah
	movw $dap, %si
	int $0x13
	movw $msg_load, %si

	jc panic

# Get memory map.

	xorl %ebx, %ebx
	movw $E820_START, %di

0:
	cmpw $E820_LIMIT, %di

	jg 0f

	movl $0xE820, %eax
	movl $24, %ecx # Requested entry size.
	movl $0x534D4150, %edx # Big-endian "SMAP".
	movl $E820_ACPI_USABLE, 20(%di) # In case we get a 20 byte entry.
	int $0x15

	jc 0f

	addw $24, %di
	testl %ebx, %ebx

	jnz 0b

0:
	cld

	xorl %eax, %eax
	movw $24 / 4, %cx
	rep stosl

	popw %dx # Restore boot drive number.

	jmp LOADER_PADDR

# Out: ax - A20 line status flag.

check_a20:
	pushw %dx
	pushw %si
	pushw %di
	pushw %es

	movw $0xFFFF, %ax
	movw %ax, %es

	xorw %ax, %ax

	movw $0x7DFE, %si
	movw $0x7E0E, %di

	movw %ds:(%si), %dx
	cmpw %dx, %es:(%di)

	jne 0f

	notw %ds:(%si)
	movw %ds:(%si), %dx
	cmpw %dx, %es:(%di)
	notw %ds:(%si)

	je 1f

0:
	movw $1, %ax

1:
	popw %es
	popw %di
	popw %si
	popw %dx

	ret

# Out: ax - A20 line status flag.

poll_a20:
	pushw %cx

	movw $0xFFFF, %cx

0:
	call check_a20
	testb $1, %al

	jnz 0f

	loop 0b

0:
	popw %cx

	ret

flush_ps2_input:
	pushw %ax

0:
	inb $PS2_STATUS_PORT, %al
	testb $PS2_INPUT_FULL, %al

	jnz 0b

	popw %ax

	ret

wait_for_ps2_output:
	pushw %ax

0:
	inb $PS2_STATUS_PORT, %al
	testb $PS2_OUTPUT_FULL, %al

	jz 0b

	popw %ax

	ret

.include "print.S"
.include "panic.S"

.align 16

dap:
	DISK_ADDR_PACKET 1, LOADER_PADDR, 3

component_prefix:
	.asciz "MBR: "

msg_a20:
	.asciz "Can not enable A20 line"

msg_load:
	.asciz "Can not load loader"

. = 440

.skip 4 # Unique disk ID.
.skip 2 # Reserved.

PARTITION BOOTABLE, 0x7F, 4, 64
PARTITION 0, 0, 0, 0
PARTITION 0, 0, 0, 0
PARTITION 0, 0, 0, 0

.word 0xAA55
