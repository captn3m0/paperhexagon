/* Device entry shim — replaces the SDK's buildsupport/setup.c.
 *
 * Same job (route newlib's allocator to pd->system->realloc), plus one
 * critical addition: ZERO OUR OWN .BSS at init. The loader allocates the
 * whole pdex image from the device heap, which is 0xAA-poisoned, and the
 * pdex.bin file only covers text+data — on device firmware 3.1.0-beta.7 the
 * BSS tail arrived unzeroed. The simulator and emulators hand out zeroed
 * pages, so this only ever crashed on hardware: first in
 * __register_exitproc (atexit list head = poison), then in getenv
 * (GLIBCXX_TUNABLES lookup walking a poisoned `environ`) — both newlib
 * globals living at the end of .bss.
 *
 * Ordering matters: `pdrealloc` below is itself a .bss static, so the wipe
 * must happen BEFORE it is assigned.
 */
#include <stddef.h>
#include <string.h>
#include "pd_api.h"

typedef int (PDEventHandler)(PlaydateAPI* playdate, PDSystemEvent event, uint32_t arg);

extern PDEventHandler eventHandler;

static void* (*pdrealloc)(void* ptr, size_t size);

#if TARGET_PLAYDATE
extern char __bss_start__[];
extern char __bss_end__[];
#endif

int eventHandlerShim(PlaydateAPI* playdate, PDSystemEvent event, uint32_t arg)
{
	if ( event == kEventInit )
	{
		/* NOTE: an earlier revision memset [__bss_start__,__bss_end__) here,
		 * but pdc drops the load-time relocation for literal-pool words that
		 * reference linker-script symbols, so the range came out unrelocated
		 * at runtime. The zeroing is done at BUILD time instead: the Makefile
		 * objcopy's .bss into zero-filled PROGBITS, so the loader's image
		 * copy itself delivers zeroed statics (compression eats the zeros). */
		pdrealloc = playdate->system->realloc;
	}

	return eventHandler(playdate, event, arg);
}

#if TARGET_PLAYDATE

void* _malloc_r(struct _reent* _REENT, size_t nbytes) { return pdrealloc(NULL,nbytes); }
void* _realloc_r(struct _reent* _REENT, void* ptr, size_t nbytes) { return pdrealloc(ptr,nbytes); }
void _free_r(struct _reent* _REENT, void* ptr ) { if ( ptr != NULL ) pdrealloc(ptr,0); }

/* Bare-metal newlib syscall stubs. The sdl-playdate fork used to provide a
 * few of these; with SDL out of the link they live here. All are inert —
 * no files, no terminal, no processes on the device. */
int  _isatty(int fd) { (void)fd; return 0; }
int  _kill(int pid, int sig) { (void)pid; (void)sig; return -1; }
int  _getpid(void) { return 1; }
int  _stat(const char *path, void *st) { (void)path; (void)st; return -1; }
int  _fstat(int fd, void *st) { (void)fd; (void)st; return -1; }
int  _close(int fd) { (void)fd; return -1; }
int  _lseek(int fd, int off, int whence) { (void)fd; (void)off; (void)whence; return -1; }
int  _read(int fd, char *buf, int len) { (void)fd; (void)buf; (void)len; return -1; }
int  _write(int fd, const char *buf, int len) { (void)fd; (void)buf; return len; }
void _exit(int code) { (void)code; for (;;) {} }

#else

void* malloc(size_t nbytes) { return pdrealloc(NULL,nbytes); }
void* realloc(void* ptr, size_t nbytes) { return pdrealloc(ptr,nbytes); }
void  free(void* ptr ) { if ( ptr != NULL ) pdrealloc(ptr,0); }

#endif
