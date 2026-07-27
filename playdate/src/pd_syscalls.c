/* Newlib syscall stubs the SDK's own buildsupport/setup.c does not provide.
 *
 * The device link is plain `arm-none-eabi-g++ -nostartfiles ... -lm` — no
 * --specs=nosys.specs — so newlib's reentrant syscall wrappers pulled in
 * from libc.a have nothing else in the link to resolve their underlying
 * syscalls against. Traced from the actual link map (obj-pd-device/pdex.map)
 * rather than guessed — and re-traced twice more as float-formatting sources
 * were fixed one by one (ofToString, ofxXmlSettings) without this need going
 * away, because none of those were the real root:
 *
 *   _isatty/_fstat/_read/_write/_close/_lseek — from libstdc++'s verbose
 *     terminate handler (vterminate.o), pulled in transitively by
 *     `operator new`'s bad_alloc path (new_op.o -> __cxa_throw), which every
 *     `new` expression in this -fno-exceptions build still references even
 *     though nothing here can actually catch what it throws. The handler
 *     calls __cxa_demangle (cp-demangle.o) to print the escaping exception's
 *     type name, which calls sprintf -> svfprintf.o -> newlib's _dtoa_r
 *     (dtoa.o) -> dtoa's own internal assert() (baked into the prebuilt
 *     libc.a, not NDEBUG'd out) -> __assert_func -> fiprintf(stderr, ...) ->
 *     the full stdio chain (__sinit/__sfp/makebuf.o call _isatty_r/_fstat_r
 *     to pick buffering; the default FILE read/write/close/seek callbacks in
 *     stdio.o call _read_r/_write_r/_close_r/_lseek_r). Eliminating this for
 *     real would mean installing a custom std::set_terminate() handler that
 *     doesn't print/demangle — a change to C++ runtime behavior, not a
 *     formatting choice, so left alone here.
 *   _kill/_getpid — newlib's raise() (signal.o) calls kill(getpid(), sig);
 *     raise() is abort()'s (abort.o) path when a signal isn't caught — i.e.
 *     the dtoa assert() above, or std::terminate()'s own default abort() if
 *     no handler prints successfully.
 *   _exit — abort()'s tail call after raise(SIGABRT) goes unhandled.
 *
 * _stat is NOT referenced anywhere in the link (confirmed via the map's
 * cross-reference table) — dead from the start, dropped.
 *
 * Genuinely fixed along the way (kept, not reverted): ofMain.h's ofToString
 * used to format via std::ostringstream, whose operator<< pulls in the same
 * dtoa unconditionally for ANY streamed numeric type; it's now explicit
 * template specializations with hand-rolled bodies for the only types
 * actually used (int/char/std::string). ofxXmlSettings.h's setValue(int)
 * used plain snprintf (unconditionally float-capable, regardless of format
 * string) instead of sniprintf; its setValue(double) overload had zero
 * callers and is gone. Neither was the true root, but both were real,
 * avoidable float-formatting surface — see git history around 2026-07-27.
 */
#include "pd_api.h"

extern PlaydateAPI *pd;

int  _isatty(int fd) { (void)fd; return 0; }
int  _kill(int pid, int sig) { (void)pid; (void)sig; return -1; }
int  _getpid(void) { return 1; }
int  _fstat(int fd, void *st) { (void)fd; (void)st; return -1; }
int  _close(int fd) { (void)fd; return -1; }
int  _lseek(int fd, int off, int whence) { (void)fd; (void)off; (void)whence; return -1; }
int  _read(int fd, char *buf, int len) { (void)fd; (void)buf; (void)len; return -1; }
int  _write(int fd, const char *buf, int len) { (void)fd; (void)buf; return len; }

/* On an unrecoverable internal error (assert()/abort()/std::terminate()),
 * hand control back to the launcher instead of hanging forever. SDK 3.1.0+. */
void _exit(int code) { (void)code; pd->system->exitToLauncher(); __builtin_unreachable(); }
