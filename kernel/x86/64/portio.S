.global outb

.section .text

.code64

outb:
	movw %di, %dx
	movb %sil, %al
	outb %al, %dx

	ret
