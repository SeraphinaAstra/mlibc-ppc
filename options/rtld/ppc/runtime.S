#include <mlibc-asm/helpers.h>

// These helpers work before GOT relocation. Their PC-relative literals are
// resolved by the static linker, and need no dynamic relocation at runtime.
.hidden __mlibcPpcLdsoBase
PROC_START_NOCFI(__mlibcPpcLdsoBase)
	mflr 11
	bl .Lbase_pc
.Lbase_pc:
	mflr 3
	lwz 0, .Lbase_delta-.Lbase_pc(3)
	add 3, 3, 0
	mtlr 11
	blr
.Lbase_delta:
	.long __ehdr_start-.Lbase_pc
PROC_END_NOCFI(__mlibcPpcLdsoBase)

.hidden __mlibcPpcDynamic
PROC_START_NOCFI(__mlibcPpcDynamic)
	mflr 11
	bl .Ldynamic_pc
.Ldynamic_pc:
	mflr 3
	lwz 0, .Ldynamic_delta-.Ldynamic_pc(3)
	add 3, 3, 0
	mtlr 11
	blr
.Ldynamic_delta:
	.long _DYNAMIC-.Ldynamic_pc
PROC_END_NOCFI(__mlibcPpcDynamic)

// PPC32 has no TLS descriptor relocations; its __tls_get_addr call uses the
// generic runtime. PLT symbols are resolved eagerly by the loader.
GNU_STACK_NOTE()
