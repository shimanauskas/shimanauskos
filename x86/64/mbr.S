.global _start

.code16

_start:
	cli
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

	movw $dap, %si
	movb $0x42, %ah
	int $0x13
	jc error

	movw $0x500, %di
	xorl %ebx, %ebx

0:
	movl $1, 20(%di)
	movl $0x534D4150, %edx
	movl $0xE820, %eax
	movl $24, %ecx
	int $0x15
	addw $24, %di
	testl %ebx, %ebx
	jnz 0b

	xorl %eax, %eax
	movl $12, %ecx
	stosl

	movw $0x9000, %di
	movl $0x1C00, %ecx
	xorl %eax, %eax
	rep stosl

	movw $0x9FF8, %di
	movw $0x9003, (%di)
	movw $0x9000, %di
	movw $0xA003, (%di)
	movw $0xA000, %di
	movw $0xB003, (%di)
	movw $0xB000, %di
	movw $0xC003, (%di)

	movw $0xC000, %di
	movl $3, %eax

0:
	movl %eax, (%di)
	addl $0x1000, %eax
	addw $8, %di
	cmpw $0xC800, %di
	jne 0b

	movw $0x9800, %di
	movw $0xD003, (%di)
	movw $0xD000, %di
	movw $0xE003, (%di)
	movw $0xE000, %di
	movw $0xF003, (%di)

	movw $dap, %si
	movw 2(%si), %cx
	addw $7, %cx
	shrw $3, %cx
	movw $0xF000, %di
	movl $0x10003, %eax

0:
	movl %eax, (%di)
	addl $0x1000, %eax
	addw $8, %di
	loop 0b

	movl $0xA0, %eax
	movl %eax, %cr4

	movl $0x9000, %eax
	movl %eax, %cr3

	movl $0xC0000080, %ecx
	rdmsr
	orl $0x100, %eax
	wrmsr

	movl %cr0, %eax
	orl $0x80010001, %eax
	movl %eax, %cr0

	lgdt gdtr

	ljmp $8, $trampoline

error:
	movw $message, %si
	movb $0xE, %ah
	movb $0, %bh

print:
	lodsb
	orb %al, %al
	jz halt
	int $0x10
	jmp print

halt:
	hlt
	jmp halt

a20waitout:
	inb $0x64, %al
	testb $2, %al
	jnz a20waitout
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
	.word 17
	.word 0
	.word 0x1000
	.long 1
	.long 0

gdt:
	.quad 0
	.quad 0x00209A0000000000
	.quad 0x0000920000000000

gdtr:
	.word 0x17
	.quad gdt

message:
	.asciz "Can't load kernel!"

. = 510

.word 0xAA55
