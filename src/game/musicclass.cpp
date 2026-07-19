// Super Hexagon `musicclass` — matched method implementations.
#include "musicclass.h"
#include <iostream>
#include "ofMain.h"
#include <vector>
#include <string>
#include <new>
#include "songdata.h"
#include <cstdlib>   // getenv

// SUPERHEX_NOAUDIO=1 disables all music/SFX loading + playback — a runtime
// escape hatch for headless/CI runs and machines without a working OpenAL device.
static bool audio_off() { static bool off = std::getenv("SUPERHEX_NOAUDIO") != nullptr; return off; }

// Construct the beat-data list and the inline sound-player arrays (beatdata,
// music[6], effects[16]) implicitly as members, then reset the playback
// bookkeeping. (Defined first so this TU's ios_base::Init static ctor is named
// after it.)
// Start with nothing loaded or playing. (fadein is left to zero-init, matching
// the original ctor, which never stores it.)
musicclass::musicclass()
    : loadedsong(-1),     // no song data loaded
      curtrack(-1),       // no track playing
      fade_1d6f4(0),      // fade-out frames remaining
      replaycount(0),     // replay counter
      effectsmuted(0) {}  // effects not muted

void musicclass::stop() {
    int cur = curtrack;
    if (cur >= 0) {
        music[cur].stop();
        curtrack = -1;
    }
}

void musicclass::processmusicfade() {
    int cur = curtrack;
    if (cur < 0) {
        fade_1d6f4 = 0;
        return;
    }
    int left = --fade_1d6f4;
    if (left > 0)
        music[cur].setVolume((float)left / 45.0f);   // fade out over 45 frames
    else {
        music[cur].stop();
        curtrack = -1;
    }
}

void musicclass::processmusicfadein() {
    unsigned cur = (unsigned)curtrack;
    int left = --fadein;
    if (cur > 5)                                             // -1 or out of range: nothing playing
        return;
    if (left > 0)
        music[cur].setVolume((float)(30.0 - (double)left) / 30.0f);  // fade in over 30 frames
    else
        music[cur].setVolume(1.0f);
}

void musicclass::processmusic() {
    if (fade_1d6f4 > 0)
        processmusicfade();
    if (fadein > 0)
        processmusicfadein();
}

void musicclass::playef(int ef) {
    if (audio_off() || effectsmuted != 0)                                  // effects muted
        return;
    effects[ef].play();
}

void musicclass::playef(int ef, int posMS) {
    if (audio_off() || effectsmuted != 0)
        return;
    effects[ef].play();
    if (posMS > 0)
        effects[ef].setPositionMS(posMS);
}


// Switch to a music track. Stop the current one, fade the new one in, and start
// it: from the beginning the first time a main track (1..3) plays, otherwise
// from a random position in the loop so replays feel fresh.
void musicclass::play(int track) {
    if (audio_off()) return;
    int cur = curtrack;
    if (cur == track)
        return;
    if (cur != -1) {
        music[cur].stop();
    }
    curtrack = track;
    if (track == -1)
        return;
    fadein = 0x1e;                               // fade in over 30 frames

    if (track == 1 || track == 2 || track == 3) {
        static const int t1[3] = {27477, 80410, 110000};
        static const int t2[8] = {29000, 44000, 44000, 57500, 29000, 44000, 44000, 57500};
        static const int t3[2] = {30000, 45000};
        int pos = 0;
        if (replaycount != 0) {                  // replay: random start position
            float rmax = track == 1 ? 4.0f : (track == 2 ? 9.0f : 3.0f);
            const int *tbl = track == 1 ? t1 : (track == 2 ? t2 : t3);
            int n = track == 1 ? 3 : (track == 2 ? 8 : 2);
            int idx = (int)ofRandom(rmax) - 1;
            if ((unsigned)idx < (unsigned)n)
                pos = tbl[idx];
        }
        // No seek: OF 0.12's streaming ofOpenALSoundPlayer::setPositionMS is
        // unlocked and races the background stream thread's sf_read, corrupting
        // libsndfile's state mid-read (audio glitch, then a hard freeze). OF
        // provides no thread-safe streaming seek (setPositionMS/getPositionMS
        // both skip the mutex play()/stop() take — an upstream bug), so we don't
        // seek streamed music at all. Cost: replays start from the loop's start
        // instead of a fresh random offset. `pos` is retained above only so the
        // replay RNG draw stays in step with the original.
        (void)pos;
        music[track].play();
        replaycount = replaycount + 1;
    } else {
        music[track].play();
    }
    loadsongdata(track);
    processmusicfadein();
}


// Load the six streamed music tracks (looping) and the sixteen sound effects.
void musicclass::loadmusic() {
    if (audio_off()) return;
    static const char *const musicfiles[6] = {
        "data/music/music0.dat", "data/music/music1.dat", "data/music/music2.dat",
        "data/music/music3.dat", "data/music/music4.dat", "data/music/music5.dat",
    };
    for (int i = 0; i < 6; i++)
        music[i].loadSound(ofToDataPath(musicfiles[i]), true);
    for (int i = 0; i < 6; i++)
        music[i].setLoop(true);
    static const char *const fx[16] = {
        "data/sounds/begin.ogg", "data/sounds/excellent.ogg", "data/sounds/gameover.ogg",
        "data/sounds/start.ogg", "data/sounds/die.ogg", "data/sounds/rankup.ogg",
        "data/sounds/line.ogg", "data/sounds/triangle.ogg", "data/sounds/square.ogg",
        "data/sounds/pentagon.ogg", "data/sounds/hexagon.ogg", "data/sounds/menuselect.ogg",
        "data/sounds/menuchoose.ogg", "data/sounds/awesome.ogg", "data/sounds/wonderful.ogg",
        "data/sounds/superhexagon.ogg",
    };
    for (int i = 0; i < 16; i++)
        effects[i].loadSound(ofToDataPath(fx[i]), false);
}

// Parse the current track's comma-separated beat-timing data into musicbuf
// (track 2's values are scaled from sample counts to frames).
void musicclass::loadsongdata(int track) {
    if (loadedsong == track || track == 0)
        return;
    loadedsong = track;
    int idx = (track >= 1 && track <= 5) ? track : 0;
    beatdata = ofSplitString(songdata[idx], ",");
    int n = (int)beatdata.size();
    for (int i = 0; i < n; i++) {
        int v = ofToInt(beatdata[i]);
        musicbuf[i] = track == 2 ? (int)((double)v * 4.17232506322307e-08) : v;
    }
}

void musicclass::createmusicblob() {}

void musicclass::fadeout() {
    if (fade_1d6f4 == 0)
        fade_1d6f4 = 46;
}

// clear the music state buffer
void musicclass::musicinit() {
    for (int i = 0; i < 0x11940 / 4; i++)
        musicbuf[i] = 0;
    field_1d4d8 = 0;
}
