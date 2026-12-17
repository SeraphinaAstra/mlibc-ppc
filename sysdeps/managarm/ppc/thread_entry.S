#include <mlibc-asm/helpers.h>

PROC_START_NOCFI(__mlibc_start_thread)
	lwz 3, 16(1)
	lwz 4, 20(1)
	lwz 5, 24(1)
	// Keep the caller linkage below the argument record: a C callee stores
	// its return address at SP+4 before allocating its own frame.
	bl __mlibc_enter_thread
	trap
PROC_END_NOCFI(__mlibc_start_thread)

GNU_STACK_NOTE()
