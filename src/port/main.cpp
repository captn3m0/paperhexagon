// Reconstructed main() for Super Hexagon
// Based on disassembly of original binary at 0x410590: the original news the
// 0x3ecd8-byte `superhex` app object (vtable @0x7c4290) and runs it via
// ofSetupOpenGL(768, 480, OF_WINDOW) + ofRunApp.
#include "ofMain.h"
#include "ofAppGlutWindow.h"
#include "ofAppRunner.h"
#include "superhex.h"

int main(int argc, char *argv[]) {
    ofAppGlutWindow *window = new ofAppGlutWindow();
    ofSetupOpenGL(window, 768, 480, OF_WINDOW);
    ofRunApp(new superhex());
    return 0;
}
