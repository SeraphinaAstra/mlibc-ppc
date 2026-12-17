#include "mlibc/tcb.hpp"
#include <abi-bits/errno.h>
#include <bits/ensure.h>
#include <bits/syscall.h>
#include <mlibc/all-sysdeps.hpp>
#include <string.h>

// TEST ONLY: PowerPC Linux system calls, to run under qemu-ppc.
#define SYS_EXIT 234 // exit_group
#define SYS_WRITE 4
#define SYS_MMAP 90

// ANCHOR: stub
#define STUB()                                                                                     \
	({                                                                                             \
		__ensure(!"STUB function was called");                                                     \
		__builtin_unreachable();                                                                   \
	})
// ANCHOR_END: stub

namespace mlibc {

void Sysdeps<LibcPanic>::operator()() {
	sysdep<LibcLog>("!!! mlibc panic !!!");
	sysdep<Exit>(-1);
	__builtin_trap();
}

void Sysdeps<LibcLog>::operator()(const char *msg) {
	ssize_t unused;
	sysdep<Write>(2, msg, strlen(msg), &unused);
}

int Sysdeps<Isatty>::operator()(int fd) {
	(void)fd;
	// this returns ENOTTY when it is not a tty, but we do not have a proper implementation
	// so always return that a file is a tty
	return 0;
}

int Sysdeps<Write>::operator()(int fd, void const *buf, size_t size, ssize_t *ret) {
	*ret = syscall(SYS_WRITE, fd, buf, size);
	// this can never fail in the demo os
	return 0;
}

int Sysdeps<TpSet>::operator()(void *pointer) {
	asm volatile("mr 2, %0" ::"r"(pointer));
	// this can never fail in the demo os
	return 0;
}

int Sysdeps<AnonAllocate>::operator()(size_t size, void **pointer) {
	auto out = syscall(
	    SYS_MMAP, nullptr, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0
	);
	*pointer = (void *)out;
	if (out < 0 && out > -4096)
		return ENOMEM; // the syscall does not return a proper errno, so use ENOMEM
	return 0;
}

int Sysdeps<AnonFree>::operator()(void *, size_t) {
	return 0;
} // no-op

int Sysdeps<Seek>::operator()(int fd, off_t off, int whence, off_t *out) {
	long long pos; // _llseek
	long r = syscall(140, fd, (long)(off >> 32), (long)off, &pos, whence);
	if (r < 0)
		return -r;
	*out = pos;
	return 0;
}

void Sysdeps<Exit>::operator()(int status) {
	syscall(SYS_EXIT, status);
	__builtin_unreachable();
}

// ANCHOR: stubbed-sysdep
int Sysdeps<Close>::operator()(int fd) {
	long r = syscall(6, fd);
	return r < 0 ? -r : 0;
}
// ANCHOR_END: stubbed-sysdep

int Sysdeps<FutexWake>::operator()(int *p, bool all) {
	syscall(221, p, 1, all ? 0x7fffffff : 1); // futex wake
	return 0;
}
int Sysdeps<FutexWait>::operator()(int *p, int expected, timespec const *) {
	long r = syscall(221, p, 0, expected, 0); // futex wait, no timeout
	return r < 0 ? -r : 0;
}
int Sysdeps<Read>::operator()(int fd, void *buf, size_t size, ssize_t *ret) {
	long r = syscall(3, fd, buf, size);
	if (r < 0)
		return -r;
	*ret = r;
	return 0;
}
int Sysdeps<Open>::operator()(const char *path, int flags, mode_t mode, int *fd) {
	long r = syscall(5, path, flags, mode);
	if (r < 0)
		return -r;
	*fd = r;
	return 0;
}
int Sysdeps<VmMap>::operator()(void *hint, size_t size, int prot, int flags, int fd, off_t off, void **window) {
	long r = syscall(90, hint, size, prot, flags, fd, (long)off);
	if (r < 0 && r > -4096)
		return -r;
	*window = (void *)r;
	return 0;
}
int Sysdeps<VmProtect>::operator()(void *p, size_t size, int prot) {
	long r = syscall(125, p, size, prot);
	return r < 0 ? -r : 0;
}

int Sysdeps<VmUnmap>::operator()(void *p, size_t size) {
	long r = syscall(91, p, size);
	return r < 0 ? -r : 0;
}
int Sysdeps<ClockGet>::operator()(int, time_t *, long *) {
	STUB();
}

} // namespace mlibc
