// PPC32 userspace compiler ABI helpers. The kernel performs each operation
// on physical RAM with scheduler preemption excluded. There is no userspace
// lock that could deadlock a signal handler or fail across shared mappings.
#include <hel-syscalls.h>
#include <stdint.h>
#include <stddef.h>

namespace {
uint64_t operate(const volatile void *pointer, unsigned operation,
		uint64_t operand = 0, uint64_t expected = 0, uint64_t *changed = nullptr) {
	uint64_t old, success;
	auto error = helSyscall4_2(kHelCallPpcAtomic64,
		reinterpret_cast<HelWord>(pointer), operation, operand, expected, &old, &success);
	if (error)
		__builtin_trap();
	if (changed)
		*changed = success;
	return old;
}
using Aliased64 [[gnu::may_alias]] = uint64_t;
}

extern "C" {
bool ppcIsLockFree(size_t, const volatile void *) asm("__atomic_is_lock_free");
bool ppcIsLockFree(size_t size, const volatile void *pointer) {
	// Subword operations use a native word reservation; the 64-bit helpers
	// above enter the kernel and must never be advertised as lock-free.
	return (size == 1 || size == 2 || size == 4)
		&& !(reinterpret_cast<uintptr_t>(pointer) & (size - 1));
}
uint64_t ppcLoad8(const volatile void *, int) asm("__atomic_load_8");
void ppcStore8(volatile void *, uint64_t, int) asm("__atomic_store_8");
uint64_t ppcExchange8(volatile void *, uint64_t, int) asm("__atomic_exchange_8");
bool ppcCompareExchange8(volatile void *, void *, uint64_t, int, int)
	asm("__atomic_compare_exchange_8");

uint64_t ppcLoad8(const volatile void *pointer, int) {
	return operate(pointer, kHelPpcAtomic64Load);
}
void ppcStore8(volatile void *pointer, uint64_t value, int) {
	operate(pointer, kHelPpcAtomic64Store, value);
}
uint64_t ppcExchange8(volatile void *pointer, uint64_t value, int) {
	return operate(pointer, kHelPpcAtomic64Exchange, value);
}
bool ppcCompareExchange8(volatile void *pointer, void *expected, uint64_t desired, int, int) {
	auto expectedValue = static_cast<Aliased64 *>(expected);
	uint64_t changed;
	auto old = operate(pointer, kHelPpcAtomic64CompareExchange, desired, *expectedValue, &changed);
	if (!changed)
		*expectedValue = old;
	return changed;
}
uint64_t ppcFetchAdd8(volatile void *, uint64_t, int) asm("__atomic_fetch_add_8");
uint64_t ppcFetchAdd8(volatile void *pointer, uint64_t value, int) {
	return operate(pointer, kHelPpcAtomic64FetchAdd, value);
}
uint64_t ppcFetchSub8(volatile void *, uint64_t, int) asm("__atomic_fetch_sub_8");
uint64_t ppcFetchSub8(volatile void *pointer, uint64_t value, int) {
	return operate(pointer, kHelPpcAtomic64FetchSub, value);
}
uint64_t ppcFetchOr8(volatile void *, uint64_t, int) asm("__atomic_fetch_or_8");
uint64_t ppcFetchOr8(volatile void *pointer, uint64_t value, int) {
	return operate(pointer, kHelPpcAtomic64FetchOr, value);
}
uint64_t ppcFetchAnd8(volatile void *, uint64_t, int) asm("__atomic_fetch_and_8");
uint64_t ppcFetchAnd8(volatile void *pointer, uint64_t value, int) {
	return operate(pointer, kHelPpcAtomic64FetchAnd, value);
}
uint64_t ppcFetchXor8(volatile void *, uint64_t, int) asm("__atomic_fetch_xor_8");
uint64_t ppcFetchXor8(volatile void *pointer, uint64_t value, int) {
	return operate(pointer, kHelPpcAtomic64FetchXor, value);
}
uint64_t ppcFetchNand8(volatile void *, uint64_t, int) asm("__atomic_fetch_nand_8");
uint64_t ppcFetchNand8(volatile void *pointer, uint64_t value, int) {
	return operate(pointer, kHelPpcAtomic64FetchNand, value);
}
} // extern C
