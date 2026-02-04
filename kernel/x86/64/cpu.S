.global invlpg

.section .text

.code64

invlpg:
	invlpg (%rdi)

	ret
