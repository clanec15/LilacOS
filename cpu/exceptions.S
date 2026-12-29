
.section .vectors, "ax"

.set noreorder

.org 0x000
park:
	beq $zero, $zero, park
	nop

.org 0x180
int_jump:
    j save_ctx
    nop

.org 0x200
int_jumps:
    j save_ctx
    nop



.org 0x250
.set noat
save_ctx:
	addiu $sp, $sp, -152
	move $k0, $sp

    addiu $k1, $sp, 152
    sw $k1, 116($k0)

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
    sw $30, 120($k0)
    sw $31, 124($k0)
	
    mfhi $k1
    sw $k1, 128($k0)
    mflo $k1
    sw $k1, 132($k0)

    mfc0  $k1, $12          
    sw    $k1, 136($k0)     

    mfc0  $k1, $13          
    sw    $k1, 140($k0)     

    mfc0  $k1, $14          
    sw    $k1, 144($k0)     

    mfc0  $k1, $8           
    sw    $k1, 148($k0)     
    move  $a0, $k0

    addiu $sp, $sp, -16

    jal exception
    nop
    addiu $sp, $sp, 16

    move $k0, $sp
    
    lw $k1, 136($k0)
    mtc0 $k1, $12
    lw $k1, 144($k0)
    mtc0 $k1, $14

    lw $k1, 128($k0)
    mthi $k1
    lw $k1, 132($k0)
    mtlo $k1

    lw    $1,    4($k0)
    lw    $2,    8($k0)
    lw    $3,   12($k0)
    lw    $4,   16($k0)
    lw    $5,   20($k0)
    lw    $6,   24($k0)
    lw    $7,   28($k0)
    lw    $8,   32($k0)
    lw    $9,   36($k0)
    lw    $10,  40($k0)
    lw    $11,  44($k0)
    lw    $12,  48($k0)
    lw    $13,  52($k0)
    lw    $14,  56($k0)
    lw    $15,  60($k0)
    lw    $16,  64($k0)
    lw    $17,  68($k0)
    lw    $18,  72($k0)
    lw    $19,  76($k0)
    lw    $20,  80($k0)
    lw    $21,  84($k0)
    lw    $22,  88($k0)
    lw    $23,  92($k0)
    lw    $24,  96($k0)
    lw    $25, 100($k0)
    lw    $28, 112($k0)
    lw    $30, 120($k0)
    lw    $31, 124($k0)

    lw $29, 116($k0)
    ehb
    eret
    nop

.set at


.section .text

.global timer_init
timer_init:
    mfc0 $t0, $9, 0
    li $t3, 5000000
    addu $t0, $t0, $t3
    mtc0 $t0, $11, 0
    mfc0 $t1, $12, 0
    ori $t1, $t1, 0x8001
    mtc0 $t1, $12, 0
    ehb
    jr $ra
    nop