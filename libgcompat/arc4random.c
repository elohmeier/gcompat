#include <stddef.h>     /* size_t */
#include <stdint.h>     /* uint32_t */
#include <stdlib.h>     /* random */
#include <sys/random.h> /* getrandom */

/**
 * Generate cryptographically secure random number.
 *
 * GLIBC 2.36+. Uses getrandom() syscall for secure randomness.
 */
uint32_t arc4random(void)
{
	uint32_t val;

	if (getrandom(&val, sizeof(val), 0) == sizeof(val)) {
		return val;
	}
	/* Fallback if getrandom fails (shouldn't happen) */
	return (uint32_t)random();
}

/**
 * Fill buffer with cryptographically secure random bytes.
 */
void arc4random_buf(void *buf, size_t nbytes)
{
	getrandom(buf, nbytes, 0);
}

/**
 * Generate uniform random number in range [0, upper_bound).
 */
uint32_t arc4random_uniform(uint32_t upper_bound)
{
	uint32_t min, r;

	if (upper_bound < 2) {
		return 0;
	}
	/* Avoid modulo bias */
	min = -upper_bound % upper_bound;
	for (;;) {
		r = arc4random();
		if (r >= min) {
			break;
		}
	}
	return r % upper_bound;
}
