// Reconstructed main() for Paper Hexagon
// Based on disassembly of original binary at 0x410590: the original news the
// 0x3ecd8-byte `superhex` app object (vtable @0x7c4290) and runs it via
// ofSetupOpenGL(768, 480, OF_WINDOW) + ofRunApp.
//
// NOTE the object is *zero-initialised before construction* — the original does
//   p = operator new(0x3ecd8);  memset(p, 0, 0x3ecd8);  new(p) superhex();
// A plain `new superhex()` leaves any field no constructor touches holding
// whatever was on the heap. Under the original GLUT backend that happened to be
// zero (fresh pages), but ofSetupOpenGL churns the heap first (GLFW/GL context
// creation allocates), so `new superhex()` reused dirtied memory and a few
// uninitialised gameclass fields (state8, hyperflag, stale enemy active-flags)
// read as garbage. We zero the block before constructing.
//
// calloc (not `memset` + placement-new): at -O1 the compiler elides a memset
// that precedes a placement-new — it treats the constructor as fully
// initialising the object, making the zero writes dead. calloc zeroes inside
// libc, where it can't be elided, and the fields no constructor touches keep
// those zeros. ofRunApp's ofPtr deletes the object at exit; ::operator delete
// calls free(), which reclaims calloc'd memory fine.
#include "ofMain.h"
#include "ofAppRunner.h"
#include "superhex.h"
#include <GLFW/glfw3.h>

#include <cstdlib>
#include <new>

int main(int argc, char *argv[]) {
    // Force GLFW's X11 backend. OF 0.12's ofAppGLFWWindow calls X11-only
    // functions (getX11Display() for IME / window icon / keyboard); under a
    // native Wayland GLFW context those fail ("X11: Platform not initialized")
    // and crash. X11 works on X11 sessions AND on Wayland sessions via Xwayland,
    // so this runs everywhere. (Native Wayland would need OF's window patched to
    // guard the X11 calls.) The hint must be set before OF calls glfwInit.
    glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_X11);

    // OF 0.12 API: ofSetupOpenGL creates the default window (GLFW backend, since
    // GLUT was removed) + GL context. ofRunApp(ofBaseApp*) runs the main loop.
    ofSetupOpenGL(768, 480, OF_WINDOW);

    superhex *app = static_cast<superhex *>(std::calloc(1, sizeof(superhex)));
    new (app) superhex();                    // placement-construct over the zeros
    ofRunApp(app);
    return 0;
}
