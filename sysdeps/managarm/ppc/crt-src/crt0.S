/* Static PPC32 SysV executable entry. The initial SP points to argc/auxv;
 * reserve the ABI caller linkage before calling the C entry wrapper. */
.text
.balign 4
.global _start
.type _start,@function
_start:
    mr 3,1
    lis 4,main@ha
    addi 4,4,main@l
    stwu 1,-16(1)
    bl __mlibc_entry
    twi 31,0,0
.size _start,.-_start
.section .note.GNU-stack,"",@progbits
