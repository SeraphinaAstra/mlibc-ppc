.macro end section
.section \section,"ax",@progbits
	lwz 30, 12(1)
	addi 1, 1, 32
	lwz 0, 4(1)
	mtlr 0
	blr
.endm
end .init
end .fini
.section .note.GNU-stack,"",@progbits
