.global outb

.section .text

.code64

outb:
	movb %sil, %al
	movw %di, %dx
	outb %al, %dx

	ret
