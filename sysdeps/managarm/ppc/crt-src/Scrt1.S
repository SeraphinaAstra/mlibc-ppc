.text
.balign 4
.global _start
.type _start,@function
_start:
	mr 3, 1
	stwu 1, -16(1)
	bl .Lentry_pc
.Lentry_pc:
	mflr 30
	addis 30, 30, (_GLOBAL_OFFSET_TABLE_-.Lentry_pc)@ha
	addi 30, 30, (_GLOBAL_OFFSET_TABLE_-.Lentry_pc)@l
	lwz 4, main@got(30)
	bl __mlibc_entry@plt
	trap
.size _start,.-_start
.section .note.GNU-stack,"",@progbits
