/* 
 * Newlib syscall stubs the SDK's own buildsupport/setup.c does not provide.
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
