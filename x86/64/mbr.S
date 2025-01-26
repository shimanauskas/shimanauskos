.macro partition flag, type, start, size
	.byte \flag
	.skip 3
	.byte \type
	.skip 3
	.long \start
	.long \size
.endm

.global _start

.code16

_start:
	xorw %ax, %ax
	movw %ax, %ds
	movw %ax, %es
	movw %ax, %fs
	movw %ax, %gs
	movw %ax, %ss
	movw $0x7C00, %sp

	call a20waitout
	movb $0xAD, %al
	outb %al, $0x64

	call a20waitout
	movb $0xD0, %al
	outb %al, $0x64

a20waitin:
	inb $0x64, %al
	testb $1, %al
	jz a20waitin

	inb $0x60, %al
	movb %al, %bl

	call a20waitout
	movb $0xD1, %al
	outb %al, $0x64

	call a20waitout
	movb %bl, %al
	orb %al, 2
	outb %al, $0x60

	call a20waitout
	movb $0xAE, %al
	outb %al, $0x64

	movw $128, %cx

load:
	movb $0x42, %ah
	movw $dap, %si
	int $0x13
	jc error
	addw $0x200, 4(%si)
	incb 8(%si)
	loop load

	xorl %ebx, %ebx
	movw $0x500, %di

0:
	movl $0xE820, %eax
	movw $24, %cx
	movl $0x534D4150, %edx
	movl $1, 20(%di)
	int $0x15
	addw $24, %di
	testl %ebx, %ebx
	jnz 0b

	cld

	xorl %eax, %eax
	movw $6, %cx
	rep stosl

	xorl %eax, %eax
	movw $0x1C00, %cx
	movw $0x9000, %di
	rep stosl

	movw $0x9FF8, %di
	movw $0x9003, (%di)

	movw $0x9000, %di
	movw $0xA003, (%di)

	movw $0xA000, %di
	movw $0xB003, (%di)

	movw $0xB000, %di
	movw $0xC003, (%di)

	movl $3, %eax
	movw $0x100, %cx
	movw $0xC000, %di
	call map

	movw $0x9800, %di
	movw $0xD003, (%di)

	movw $0xD000, %di
	movw $0xE003, (%di)

	movw $0xE000, %di
	movw $0xF003, (%di)

	movl $0x10003, %eax
	movw $0x20, %cx
	movw $0xF000, %di
	call map

	movl $0xA0, %eax
	movl %eax, %cr4

	movl $0x9000, %eax
	movl %eax, %cr3

	movl $0xC0000080, %ecx
	rdmsr
	orl $0x100, %eax
	wrmsr

	movl $0x80010001, %eax
	movl %eax, %cr0

	cli
	lgdt gdtr

	ljmp $8, $trampoline

error:
	movw $message, %si

print:
	cld
	lodsb
	orb %al, %al
	jz hang
	movb $0xE, %ah
	xorb %bh, %bh
	int $0x10
	jmp print

hang:
	hlt
	jmp hang

a20waitout:
	inb $0x64, %al
	testb $2, %al
	jnz a20waitout
	ret

map:
	movl %eax, (%di)
	addl $0x1000, %eax
	addw $8, %di
	loop map
	ret

.code64

trampoline:
	movw $0x10, %ax
	movw %ax, %ds
	movw %ax, %es
	movw %ax, %fs
	movw %ax, %gs
	movw %ax, %ss
	movq $0x7C00, %rsp

	movabs $0xFFFF800000000000, %rax
	jmp *%rax

.align 8

dap:
	.byte 16
	.byte 0
	.word 1
	.word 0
	.word 0x1000
	.long 1
	.long 0

gdt:
	.quad 0
	.quad 0x00AF98000000FFFF
	.quad 0x00CF92000000FFFF

gdtr:
	.word (gdtr - gdt) - 1
	.quad gdt

message:
	.asciz "Can not load kernel\r\n"

. = 446

partition 0x80, 0x7F, 1, 128
partition 0, 0, 0, 0
partition 0, 0, 0, 0
partition 0, 0, 0, 0

. = 510

.word 0xAA55
