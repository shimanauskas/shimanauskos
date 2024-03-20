.global halt
.global invlpg

halt:
	hlt
	ret

invlpg:
	invlpg (%rdi)
	ret
