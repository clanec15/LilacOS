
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

.set noat
save_ctx:
	addiu $sp, $sp, -152
	move $k0, $sp

	sw $0, 0($k0)
	sw $1, 4($k0)
    sw $2,   8($k0)
    sw $3,  12($k0)
    sw $4,  16($k0)
    sw $5,  20($k0)
    sw $6,  24($k0)
    sw $7,  28($k0)
    sw $8,  32($k0)
    sw $9,  36($k0)
    sw $10, 40($k0)
    sw $11, 44($k0)
    sw $12, 48($k0)
    sw $13, 52($k0)
    sw $14, 56($k0)
    sw $15, 60($k0)
    sw $16, 64($k0)
    sw $17, 68($k0)
    sw $18, 72($k0)
    sw $19, 76($k0)
    sw $20, 80($k0)
    sw $21, 84($k0)
    sw $22, 88($k0)
    sw $23, 92($k0)
    sw $24, 96($k0)
    sw $25, 100($k0)
	sw $0, 104($k0)
	sw $0, 108($k0)
	sw $28, 112($k0)
	


halt:
	b halt
	nop

