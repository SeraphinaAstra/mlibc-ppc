/* TEST ONLY: static PowerPC entry. r1 points at argc. */
.text
.balign 4
.global _start
.type _start,@function
_start:
	mr 3,1
	lis 4,main@ha
	addi 4,4,main@l
	stwu 1,-16(1)
	li 0,0
	stw 0,0(1)
	bl __mlibc_entry
	trap
.size _start,.-_start
.section .note.GNU-stack,"",@progbits
