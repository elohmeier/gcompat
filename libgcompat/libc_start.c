/*
 * GLIBC-compatible __libc_start_main implementation for gcompat.
 *
 * This provides the entry point expected by binaries linked against GLIBC.
 * GLIBC's crt1.o calls __libc_start_main to set up the runtime environment
 * before calling the program's main() function.
 *
 * GLIBC 2.34 changed the ABI - the init parameter is now always NULL,
 * and libpthread was merged into libc. This implementation handles both
 * old-style and new-style binaries.
 */

#include <dlfcn.h>  /* dlsym */
#include <stdlib.h> /* exit, atexit */
#include <unistd.h> /* environ */

#include "alias.h"

/* Provided by misc.c */
extern void *__libc_stack_end;

/* Register a destructor with the C runtime */
extern int __cxa_atexit(void (*func)(void *), void *arg, void *dso_handle);

/**
 * GLIBC-compatible program initialization.
 *
 * This function is called by GLIBC's crt1.o before main().
 * The signature matches GLIBC's __libc_start_main.
 *
 * Parameters:
 *   main       - The program's main function
 *   argc       - Argument count
 *   argv       - Argument vector
 *   init       - Constructor function (NULL for GLIBC 2.34+)
 *   fini       - Destructor function (unused in modern GLIBC)
 *   rtld_fini  - Runtime linker destructor
 *   stack_end  - End of stack (for __libc_stack_end)
 *
 * Note: musl has already initialized itself by the time this is called
 * (via LD_PRELOAD mechanism), so we don't need to do full libc init.
 */
int __libc_start_main(int (*main)(int, char **, char **),
                      int argc, char **argv,
                      void (*init)(int, char **, char **),
                      void (*fini)(void),
                      void (*rtld_fini)(void),
                      void *stack_end)
{
	char **envp = argv + argc + 1;

	/* Store stack end for programs that need it */
	__libc_stack_end = stack_end;

	/* Initialize C++ exception handling TLS before anything else.
	 * __cxa_get_globals allocates thread-local exception state.
	 * Without this, __cxa_get_globals_fast may return NULL and
	 * cause crashes in C++ code that uses exceptions. */
	void *(*cxa_get_globals)(void) = dlsym(RTLD_DEFAULT, "__cxa_get_globals");
	if (cxa_get_globals != NULL) {
		(void)cxa_get_globals();
	}

	/* Register the runtime linker's destructor if provided */
	if (rtld_fini != NULL) {
		__cxa_atexit((void (*)(void *))rtld_fini, NULL, NULL);
	}

	/* Call the legacy init function if provided.
	 * Modern GLIBC 2.34+ binaries pass NULL here and use
	 * .init_array instead, which the dynamic linker handles. */
	if (init != NULL) {
		init(argc, argv, envp);
	}

	/* Run the program */
	exit(main(argc, argv, envp));

	/* Never reached, but needed for the compiler */
	return 0;
}
