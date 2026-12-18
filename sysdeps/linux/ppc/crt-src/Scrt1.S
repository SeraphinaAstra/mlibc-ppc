#include "mlibc-asm/helpers.h"

.section .text

.type main, %function
.type __mlibc_entry, %function

PROC_START(_start)
	.cfi_undefined 65 /* link register */
	mr 3, 1
	clrrwi 1, 1, 4
	li 0, 0
	stwu 0, -16(1)
	/* r30 = GOT, as secure-PLT calls expect */
	bcl 20, 31, 2f
1:	.long _GLOBAL_OFFSET_TABLE_ - 1b
2:	mflr 30
	lwz 0, 0(30)
	add 30, 0, 30
	lwz 4, main@got(30)
	bl __mlibc_entry+32768@plt
	trap
PROC_END(_start)

GNU_STACK_NOTE()
