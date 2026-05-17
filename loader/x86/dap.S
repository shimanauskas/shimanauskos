.macro DAP lba, segment, offset, len
	.word 16 # Size of this structure.
	.word \len
	.word \offset
	.word \segment
	.quad \lba
.endm
