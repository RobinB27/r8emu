#ifndef R8_UTIL
#define R8_UTIL

#include <stdint.h>
#include <time.h>

#define NS_PER_SECOND INT64_C(1000000000)

static inline int64_t ns_between(struct timespec a, struct timespec b) {
	return (b.tv_sec - a.tv_sec) * NS_PER_SECOND + (b.tv_nsec - a.tv_nsec);
}

static inline int mini(int a, int b) { return a < b ? a : b; }

static inline int maxi(int a, int b) { return a > b ? a : b; }

static inline int clampi(int v, int lo, int hi) {
	return mini(maxi(v, lo), hi);
}

#endif