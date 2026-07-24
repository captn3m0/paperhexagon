// getUserDir(char*) — real implementation, recovered from the original's
// disassembly (_ZL10getUserDirPc @ 0x4158c0; strings @ .rodata 0x7874ad..).
// XDG_DATA_HOME, else $HOME/.local/share, else ./data — warning once on
// fallback, mkdir(0777) on the resolved directory. In the original this is a
// local static in gameclass.o; the port keeps it in its own TU, so it must
// have external linkage (gameclass.cpp declares it extern).
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <sys/stat.h>

void getUserDir(char *buf) {
    static bool warnFail = true;
    const char *xdg = getenv("XDG_DATA_HOME");
    if (xdg) {
        strcpy(stpcpy(buf, xdg), "/PaperHexagon");
        mkdir(buf, 0777);
        return;
    }
    const char *home = getenv("HOME");
    if (home) {
        if (warnFail) {
            warnFail = false;
            fwrite("Couldn't find XDG_DATA_HOME.\n", 1, 0x1d, stderr);
            fwrite("Fall back to hardcoded ~/.local/share/PaperHexagon/.\n", 1, 0x35, stderr);
        }
        strcpy(stpcpy(buf, home), "/.local/share/PaperHexagon");
        mkdir(buf, 0777);
        return;
    }
    if (warnFail) {
        warnFail = false;
        fwrite("Couldn't find XDG_DATA_HOME or HOME.\n", 1, 0x25, stderr);
        fwrite("Fall back to ./data/\n", 1, 0x15, stderr);
    }
    strcpy(buf, "./data");
}
