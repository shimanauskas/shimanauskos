#include <platform/pc/ps2.h>

#include "dap.inc"

.set BOOTABLE, 0x80

.macro PARTITION flag, type, lba, len
	.byte \flag
	.skip 3
	.byte \type
	.skip 3
	.long \lba
	.long \len
.endm

.global _start

.code16

_start:
	ljmp $0, $boot

. = 11

.skip 79 # Space for a full DOS 7.1 Extended BIOS Parameter Block for FAT32.

#include "print.inc"
#include "panic.inc"

# Out: ax - A20 status flag.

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

	retw

# Out: ax - A20 status flag.

poll_a20:
	pushw %cx

	xorw %cx, %cx

0:
	callw check_a20
	testb $1, %al

	loopz 0b

	popw %cx

	retw

flush_ps2_input:
	pushw %ax

0:
	inb $PS2_STATUS_PORT, %al
	testb $PS2_INPUT_FULL, %al

	jnz 0b

	popw %ax

	retw

wait_for_ps2_output:
	pushw %ax

0:
	inb $PS2_STATUS_PORT, %al
	testb $PS2_OUTPUT_FULL, %al

	jz 0b

	popw %ax

	retw

boot:
	xorw %ax, %ax
	movw %ax, %ds
	movw %ax, %es
	movw %ax, %ss
	movl $0x7C00, %esp

	pushw %dx # Save boot drive number.

# Load loader.

	movw $msg_load, %si
	callw print

	movb $0x42, %ah
	movw $dap, %si
	int $0x13

	jc hang

	movw $msg_ok, %si
	callw print

# Enable A20.

	callw check_a20
	testb $1, %al

	jnz 0f

	movw $0x2401, %ax
	int $0x15

	callw poll_a20
	testb $1, %al

	jnz 0f

	callw flush_ps2_input
	movb $PS2_KEYBOARD_DISABLE, %al
	outb %al, $PS2_CMD_PORT

	callw flush_ps2_input
	movb $PS2_OUTPUT_PORT_READ, %al
	outb %al, $PS2_CMD_PORT

	callw wait_for_ps2_output
	inb $PS2_DATA_PORT, %al

	pushw %ax

	callw flush_ps2_input
	movb $PS2_OUTPUT_PORT_WRITE, %al
	outb %al, $PS2_CMD_PORT

	popw %ax

	callw flush_ps2_input
	orb $PS2_A20_ENABLE, %al
	outb %al, $PS2_DATA_PORT

	callw flush_ps2_input
	movb $PS2_KEYBOARD_ENABLE, %al
	outb %al, $PS2_CMD_PORT

	callw flush_ps2_input

	callw poll_a20
	testb $1, %al
	movw $msg_a20, %si

	jz panic

0:

# Get E820 memory map.

	xorl %ebx, %ebx
	movw $0x500, %di

0:
	cmpw $0x1000 - 24 * 2, %di

	jg 1f

	movl $0xE820, %eax
	movl $24, %ecx # Requested entry size.
	movl $0x534D4150, %edx # Big-endian "SMAP".
	movl $1, 20(%di) # Force valid entry in case we get 20 bytes.
	int $0x15

	jc 1f

	addw $24, %di
	testl %ebx, %ebx

	jnz 0b

1:
	cld

	# Add a terminating null entry.

	xorl %eax, %eax
	movw $24 / 4, %cx
	rep stosl

	popw %dx # Restore boot drive number.

	jmp 0x7E00

.align 4

dap:
	DISK_ADDR_PACKET 1, 0x7E00, 10

msg_load:
	.asciz "MBR: Loading loader..."

msg_ok:
	.asciz " OK\r\n"

msg_a20:
	.asciz "MBR: Can not enable A20\r\n"

. = 440

.skip 6 # Space for disk signature.

PARTITION BOOTABLE, 0x7F, 11, 64
PARTITION 0, 0, 0, 0
PARTITION 0, 0, 0, 0
PARTITION 0, 0, 0, 0

.word 0xAA55
