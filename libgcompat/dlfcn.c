#include <dlfcn.h>  /* dlopen, dlsym */
#include <stddef.h> /* NULL */
#include <stdio.h>  /* fprintf */
#include <stdlib.h> /* getenv */

void *dlmopen(long lmid, const char *pathname, int mode)
{
	if (getenv("GLIBC_FAKE_DEBUG") != NULL) {
		fprintf(stderr,
		        "loading library %s was requested in namespace %ld",
		        pathname, lmid);
	}

	return dlopen(pathname, mode);
}

void *dlvsym(void *handle, char *symbol, char *version)
{
	if (getenv("GLIBC_FAKE_DEBUG") != NULL) {
		fprintf(stderr, "symbol %s with version %s is being redirected",
		        symbol, version);
	}

	return dlsym(handle, symbol);
}

int dladdr1(const void *addr, Dl_info *info, void **extra_info, int flags)
{
	if (getenv("GLIBC_FAKE_DEBUG") != NULL) {
		fprintf(stderr, "request info of %p with flags %d", addr,
		        flags);
	}

	switch (flags) {
	case 1 /* RTLD_DL_SYMEMT */:
	case 2 /* RTLD_DL_LINKMAP */:
		return 0;
	default:
		return dladdr(addr, info);
	}
}

/**
 * Find shared object containing address.
 *
 * GLIBC 2.35+. Used by libgcc_s for optimized exception unwinding.
 * Returns -1 to force fallback to dl_iterate_phdr().
 */
struct dl_find_object {
	unsigned long long dlfo_flags;
	void *dlfo_map_start;
	void *dlfo_map_end;
	struct link_map *dlfo_link_map;
	void *dlfo_eh_frame;
	/* Additional fields omitted - not needed for stub */
};

int _dl_find_object(void *address, struct dl_find_object *result)
{
	(void)address;
	(void)result;
	/* Return -1 to indicate "not found" - libgcc_s falls back to
	 * dl_iterate_phdr() which works but is slower */
	return -1;
}
