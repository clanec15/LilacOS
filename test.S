/* Minimal MIPS Program */

.text
.globl _start
.set noreorder

_start:
	b _start
	nop

