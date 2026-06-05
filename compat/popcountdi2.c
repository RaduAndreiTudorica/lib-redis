/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Software fallback for GCC's __popcountdi2 helper.
 *
 * Redis 8 uses __builtin_popcount() / __builtin_popcountll() in
 * keymeta.h and object.h, which lowers to __popcountdi2 when building
 * without -mpopcnt.  Since Unikraft does not link libgcc on x86_64
 * (whereas ARM64 links -lgcc), provide a small portable implementation
 * here for x86_64.
 */

#include <stdint.h>

int __popcountdi2(uint64_t x);

int __popcountdi2(uint64_t x)
{
	x = x - ((x >> 1) & 0x5555555555555555ULL);
	x = (x & 0x3333333333333333ULL) + ((x >> 2) & 0x3333333333333333ULL);
	x = (x + (x >> 4)) & 0x0f0f0f0f0f0f0f0fULL;
	return (int)((x * 0x0101010101010101ULL) >> 56);
}
