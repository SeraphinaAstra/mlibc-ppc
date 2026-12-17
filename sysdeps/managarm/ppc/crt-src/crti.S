.macro begin name, section
.section \section,"ax",@progbits
.balign 4
.global \name
.hidden \name
.type \name,@function
\name:
	mflr 0
	stw 0, 4(1)
	stwu 1, -32(1)
	stw 30, 12(1)
	bl .L\name\()_pc
.L\name\()_pc:
	mflr 30
	lwz 0, .L\name\()_delta-.L\name\()_pc(30)
	add 30, 30, 0
	b .L\name\()_body
.L\name\()_delta:
	.long _GLOBAL_OFFSET_TABLE_-.L\name\()_pc
.L\name\()_body:
.endm
begin _init, .init
begin _fini, .fini
.section .note.GNU-stack,"",@progbits
