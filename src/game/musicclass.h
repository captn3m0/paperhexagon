// Reconstructed declaration of Paper Hexagon's `musicclass`. Members use
// natural compiler layout (the fixed byte offsets have been removed).
#ifndef PLAYAGON_MUSICCLASS_H
#define PLAYAGON_MUSICCLASS_H

#include <cstddef>
#include <string>
#include <vector>
#include "ofMain.h"                          // ofSoundPlayer

class musicclass {
public:
    std::vector<std::string> beatdata;       // comma-split beat timings
    int  musicbuf[30000];                    // per-jiffy beat frames (~500s @60fps);
                                             // musicinit zeroes the first 18000
    int  field_1d4d8;                        // cleared by musicinit
    int  loadedsong;                         // loaded song-data index (-1 = none)
    ofSoundPlayer music[6];                  // streamed tracks
    ofSoundPlayer effects[16];               // sound effects
    int  curtrack;                           // current music index (-1 = none)
    int  fade_1d6f4;                         // fade-out frames remaining
    int  fadein;                             // fade-in frames remaining
    int  replaycount;                        // replay counter
    char effectsmuted;                       // effects-muted flag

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

// Layout is now compiler-natural (all access is by named member).

#endif  // PLAYAGON_MUSICCLASS_H
