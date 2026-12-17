// TEST ONLY: PowerPC Linux system calls. Errors come back with CR0.SO set.
#include <bits/syscall.h>

extern "C" long __do_syscall_ret(unsigned long ret) { return ret; }

static long raw(long n, long a, long b, long c, long d, long e, long f) {
	register long r0 asm("r0") = n;
	register long r3 asm("r3") = a;
	register long r4 asm("r4") = b;
	register long r5 asm("r5") = c;
	register long r6 asm("r6") = d;
	register long r7 asm("r7") = e;
	register long r8 asm("r8") = f;
	asm volatile("sc\n\tbns+ 1f\n\tneg 3, 3\n1:"
		: "+r"(r0), "+r"(r3), "+r"(r4), "+r"(r5), "+r"(r6), "+r"(r7), "+r"(r8)
		: : "memory", "cr0", "ctr", "r9", "r10", "r11", "r12");
	return r3;
}

long __do_syscall0(long n) { return raw(n, 0, 0, 0, 0, 0, 0); }
long __do_syscall1(long n, long a) { return raw(n, a, 0, 0, 0, 0, 0); }
long __do_syscall2(long n, long a, long b) { return raw(n, a, b, 0, 0, 0, 0); }
long __do_syscall3(long n, long a, long b, long c) { return raw(n, a, b, c, 0, 0, 0); }
long __do_syscall4(long n, long a, long b, long c, long d) { return raw(n, a, b, c, d, 0, 0); }
long __do_syscall5(long n, long a, long b, long c, long d, long e) { return raw(n, a, b, c, d, e, 0); }
long __do_syscall6(long n, long a, long b, long c, long d, long e, long f) {
	return raw(n, a, b, c, d, e, f);
}
