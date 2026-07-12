// Reconstructed declaration of Super Hexagon's `superhex` — the ofBaseApp
// driver class. Port-only: this class has no byte-matching counterpart (see
// decomp/PORT.md).
//
// Layout facts (from disassembly of main() at 0x410590 and ~superhex() at
// 0x467c60 — see PORT.md): object size 0x3ecd8 bytes.
//   +0x0    vptr (ofBaseApp/ofBaseSoundInput)      -- automatic (inheritance)
//   +0x8    vptr (ofBaseSoundOutput)                -- automatic
//   +0x10   mouseX                                  -- automatic (ofBaseApp ctor)
//   +0x14   mouseY                                  -- automatic (ofBaseApp ctor)
//   +0x18   gameclass                               -- placement-new'd, size 0xc1c0
//   +0xc1d8 graphicsclass                           -- placement-new'd, size 0x14848
//   +0x20a20 musicclass                             -- placement-new'd
//   +0x3e128 helpclass (sintable @+0, costable @+0x18) -- placement-new'd
//   +0x3e170 deviceclass (20 default control-name strings + mode/param/
//           width/height ints, size 0xb0)              -- placement-new'd
//   +0x3e220..0x3ecc7 POD fields (ints/bytes), zero except:
//   +0x3e930..0x3eabc int[100] initialised to -1
//   +0x3ecc8 double = 0.4
//
// Raw-offset access is the house style here (see gameclass.h/graphicsclass.h):
// no named members beyond the byte blob, so offsets can't drift from a
// mis-inferred field layout.
#pragma once
#include "ofMain.h"
#include <cstddef>
#include "gameclass.h"
#include "graphicsclass.h"
#include "musicclass.h"
#include "helpclass.h"
#include "deviceclass.h"

class superhex : public ofBaseApp {
public:
    // The five sub-objects are real members at their fixed offsets (all
    // size-matched: gameclass 0xc1c0, graphicsclass 0x14848, musicclass 0x1d708,
    // helpclass 0x48, deviceclass 0xb0), followed by the POD tail.
    gameclass     _gc;                    // 0x18
    graphicsclass _gfx;                   // 0xc1d8
    musicclass    _music;                 // 0x20a20
    helpclass     _help;                  // 0x3e128
    deviceclass   _device;                // 0x3e170
    char          _tail[0x3ecd8 - 0x3e220]; // 0x3e220 POD tail

    superhex();
    ~superhex();

    void setup();
    void update();
    void draw();
    void exit();
    void windowResized(int w, int h);

    void keyPressed(int key);
    void keyReleased(int key);
    void mouseMoved(int x, int y);
    void mouseDragged(int x, int y, int button);
    void mousePressed(int x, int y, int button);
    void mouseReleased(int x, int y, int button);
    void gotMessage(ofMessage msg);
    void dragEvent(ofDragInfo dragInfo);

    void prepareGame();
    void gamerender();
    void gamelogic();
    void gameinput();
    void generickeypoll();

};

static_assert(offsetof(superhex, _gc)     == 0x18,    "_gc");
static_assert(offsetof(superhex, _gfx)    == 0xc1d8,  "_gfx");
static_assert(offsetof(superhex, _music)  == 0x20a20, "_music");
static_assert(offsetof(superhex, _help)   == 0x3e128, "_help");
static_assert(offsetof(superhex, _device) == 0x3e170, "_device");
static_assert(sizeof(superhex) == 0x3ecd8, "superhex size");
