#include <mlibc-asm/helpers.h>

PROC_START_NOCFI(__mlibc_signal_restore)
	// Even a zero-argument Hel call supplies a valid nine-word input array.
	// The POSIX observer adds this frame size to find the saved SignalFrame.
	stwu 1, -96(1)
	addi 3, 1, 16
	mr 5, 3
	li 0, 0
	li 4, 18
	mtctr 4
.Lzero_inputs:
	stw 0, 0(5)
	addi 5, 5, 4
	bdnz .Lzero_inputs
	lis 0, 0x8000
	ori 0, 0, 6
	// No arguments: the POSIX observer recovers the context from SP.
	sc
	trap
PROC_END_NOCFI(__mlibc_signal_restore)

GNU_STACK_NOTE()
