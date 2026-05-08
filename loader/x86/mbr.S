#include <E820.h>
#include <ps2.h>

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

	call a20waitout

	movb $PS2KEYBOARDDISABLE, %al
	outb %al, $PS2CMDPORT

	call a20waitout

	movb $READPS2OUTPUTPORT, %al
	outb %al, $PS2CMDPORT

a20waitin:
	inb $PS2STATUSPORT, %al
	testb $PS2OUTPUTFULL, %al

	jz a20waitin

	inb $PS2DATAPORT, %al

	pushw %ax

	call a20waitout

	movb $WRITEPS2OUTPUTPORT, %al
	outb %al, $PS2CMDPORT

	call a20waitout

	popw %ax

	orb $A20ENABLE, %al
	outb %al, $PS2DATAPORT

	call a20waitout

	movb $PS2KEYBOARDENABLE, %al
	outb %al, $PS2CMDPORT

	call a20waitout

# Load loader.

	movb $0x42, %ah
	movw $dap, %si
	int $0x13
	movw $msg, %si

	jc error

# Get memory map.

	xorl %ebx, %ebx
	movw $E820START, %di

0:
	cmpw $E820LIMIT, %di

	jg 0f

	movl $0xE820, %eax
	movl $E820ENTRYSIZE, %ecx # Requested entry size.
	movl $0x534D4150, %edx # Big-endian "SMAP".
	movl $E820ACPIUSABLE, 20(%di) # In case we get a 20 byte entry.
	int $0x15

	jc 0f

	addw $E820ENTRYSIZE, %di
	testl %ebx, %ebx

	jnz 0b

0:
	cld

	xorb %al, %al
	movw $E820ENTRYSIZE, %cx
	rep stosb

	popw %dx # Restore boot drive number.

	jmp 0x7E00

a20waitout:
	inb $PS2STATUSPORT, %al
	testb $PS2INPUTFULL, %al

	jnz a20waitout

	ret

hang:
	hlt

	jmp hang

error:
	cld
	lodsb
	orb %al, %al

	jz hang

	movb $0xE, %ah
	xorb %bh, %bh
	int $0x10

	jmp error

.align 16

dap:
	.byte 16
	.byte 0
	.word 3
	.word 0x7E00
	.word 0
	.quad 1

msg:
	.asciz "Can not load loader\r\n"

. = 440

.skip 4 # Unique disk ID.
.skip 2 # Reserved.

PARTITION BOOTABLE, 0x7F, 4, 64
PARTITION 0, 0, 0, 0
PARTITION 0, 0, 0, 0
PARTITION 0, 0, 0, 0

.word 0xAA55
