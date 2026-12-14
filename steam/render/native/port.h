#include <intrin.h>
#include <stdint.h>
#include <stdlib.h>
#define __builtin_bswap32 _byteswap_ulong
static __inline unsigned leading(unsigned a){unsigned long b;return _BitScanReverse(&b,a)?31-b:32;}
static __inline unsigned trailing(unsigned a){unsigned long b;return _BitScanForward(&b,a)?b:32;}
#define __builtin_clz leading
#define __builtin_ctz trailing
#define __attribute__(x)
#define __builtin_prefetch(x)
#define __sync_synchronize() _ReadWriteBarrier()
#define asm(x) __nop()
#define __restrict__ __restrict
