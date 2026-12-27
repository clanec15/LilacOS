/* Minimal MIPS Start-Up Sequence */

.section .text.boot
.globl _start
.set noreorder

_start:
	la $sp, _stack_top
	la $t0, _bss_start
	la $t1, _bss_end

bss_clear:
	beq $t0, $t1, bss_done
	nop
	sw $zero, 0($t0)
	addiu $t0, $t0, 4
	b bss_clear
	nop

bss_done:
	jal kmain
	nop

halt:
	b halt
	nop

