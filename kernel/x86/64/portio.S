.global inb
.global outb

.section .text

.code64

inb:
	movw %di, %dx
	inb %dx, %al

	ret

outb:
	movb %sil, %al
	movw %di, %dx
	outb %al, %dx

	ret
