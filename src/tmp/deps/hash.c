#include "hash.h"

const int w = 64;
const int m = 16;
const uintptr_t a = 0x02534cb3; // 39013555

// This should implement a multiplicative hash function of the form H_a(K) = floor (aK mod W / (W/M))
// Make W = 2^w, M = 2^m and a is coprime to W
uintptr_t hash (void *addr) {
	uintptr_t K = (uintptr_t)addr;
	K ^= K >> (w - m);
	return (a * K) >> (w - m);
}
