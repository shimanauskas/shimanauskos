.global outb

outb:
	movw %di, %dx
	movb %sil, %al
	outb %al, %dx
	ret
