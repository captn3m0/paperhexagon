// Reconstructed declaration of Super Hexagon's `musicclass`. Field offsets come
// from the disassembly; the OF/STL member sizes match the original layout (see
// NEXT.md), so these are real named members. The static_asserts below prove
// every member lands at its recovered offset.
#ifndef PLAYAGON_MUSICCLASS_H
#define PLAYAGON_MUSICCLASS_H

#include <cstddef>
#include <string>
#include <vector>
#include "ofMain.h"                          // ofSoundPlayer

class musicclass {
public:
    std::vector<std::string> beatdata;       // 0x0     comma-split beat timings
    int  musicbuf[0x11940 / 4];              // 0x18    beat frames (zeroed by musicinit)
    char _pad1[0x1d4d8 - (0x18 + 0x11940)];  // 0x11958 (unmodelled)
    int  field_1d4d8;                        // 0x1d4d8 (cleared by musicinit)
    int  loadedsong;                         // 0x1d4dc loaded song-data index (-1 = none)
    ofSoundPlayer music[6];                  // 0x1d4e0 streamed tracks (stride 0x18)
    ofSoundPlayer effects[16];               // 0x1d570 sound effects
    int  curtrack;                           // 0x1d6f0 current music index (-1 = none)
    int  fade_1d6f4;                         // 0x1d6f4 fade-out frames remaining
    int  fadein;                             // 0x1d6f8 fade-in frames remaining
    int  replaycount;                        // 0x1d6fc replay counter
    char effectsmuted;                       // 0x1d700 effects-muted flag

    musicclass();
    void createmusicblob();                  // no-op on this build
    void fadeout();
    void play(int);
    void playef(int);
    void playef(int, int);
    void stop();
    void processmusic();
    void processmusicfade();
    void processmusicfadein();
    void loadsongdata(int);
    void loadmusic();
    void musicinit();
};

static_assert(offsetof(musicclass, musicbuf)     == 0x18,    "musicbuf");
static_assert(offsetof(musicclass, field_1d4d8)  == 0x1d4d8, "field_1d4d8");
static_assert(offsetof(musicclass, loadedsong)   == 0x1d4dc, "loadedsong");
static_assert(offsetof(musicclass, music)        == 0x1d4e0, "music");
static_assert(offsetof(musicclass, effects)      == 0x1d570, "effects");
static_assert(offsetof(musicclass, curtrack)     == 0x1d6f0, "curtrack");
static_assert(offsetof(musicclass, fade_1d6f4)   == 0x1d6f4, "fade_1d6f4");
static_assert(offsetof(musicclass, fadein)       == 0x1d6f8, "fadein");
static_assert(offsetof(musicclass, replaycount)  == 0x1d6fc, "replaycount");
static_assert(offsetof(musicclass, effectsmuted) == 0x1d700, "effectsmuted");
static_assert(sizeof(musicclass) == 0x1d708, "musicclass size");

#endif  // PLAYAGON_MUSICCLASS_H
