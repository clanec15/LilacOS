
.section .vectors, "ax"
.set noreorder

.org 0x000
park:
	beq $zero, $zero, park
	nop

.org 0x180
registers:
	mfc0 $a0, $13, 0
	mfc0 $a1, $14, 0
	mfc0 $a2, $12, 0
	mfc0 $a3, $8, 0
	jal exception
	nop

halt:
	b halt
	nop

