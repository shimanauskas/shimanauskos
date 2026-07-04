.global _start

.section .text

.code64

_start:
	jmp bsp

. = 8

	jmp ap

bsp:
	movb $0x11, %al
	outb %al, $0x20
	outb %al, $0x80
	outb %al, $0xA0
	outb %al, $0x80

	movb $0x20, %al
	outb %al, $0x21
	outb %al, $0x80
	movb $0x28, %al
	outb %al, $0xA1
	outb %al, $0x80

	movb $4, %al
	outb %al, $0x21
	outb %al, $0x80
	movb $2, %al
	outb %al, $0xA1
	outb %al, $0x80

	movb $1, %al
	outb %al, $0x21
	outb %al, $0x80
	outb %al, $0xA1
	outb %al, $0x80

	movb $0, %al
	outb %al, $0x21
	outb %al, $0x80
	outb %al, $0xA1
	outb %al, $0x80

	call singlecore

	cli

ap:
	movq kbreak, %rsp

	call multicore

	jmp hang
