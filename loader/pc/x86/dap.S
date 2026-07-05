.macro DISK_ADDR_PACKET lba, dest, len
	.word 16 # Size of this structure.
	.word \len
	.word \dest & 0xFFFF # Offset.
	.word (\dest & ~0xFFFF) >> 4 # Segment.
	.quad \lba
.endm
