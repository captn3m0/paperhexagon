#ifndef DAT_00788190
#define DAT_00788190 (16.0)
#endif
#ifndef DAT_00788198
#define DAT_00788198 (0.81)
#endif
#ifndef DAT_007881a0
#define DAT_007881a0 (32.0)
#endif
#ifndef DAT_007881a8
#define DAT_007881a8 (48.0)
#endif
#ifndef DAT_007881b0
#define DAT_007881b0 (64.0)
#endif
#ifndef DAT_007881b8
#define DAT_007881b8 (72.0)
#endif

// Rebuild the font-size table for the current window mode, then reload the
// fonts and sync the cursor to fullscreen state. In fullscreen (game+0x14)
// the five sizes scale with the vertical stretch (sy), windowed they are the
// fixed 12/25/38/51/58.
void graphicsclass::updategraphicsmode(gameclass &game, bool toggle) {
    char *self = reinterpret_cast<char *>(this);
    char *g = reinterpret_cast<char *>(&game);
    char gVar1;
    double dVar2;
    double dVar3;
    double dVar4;

    self[0x1245c] = (char)0x1;
    clearcache();
    if (g[0x14] != (char)0x0) {
        if (toggle) {
            ofToggleFullscreen();
        }
        dVar2 = DAT_00788198 * sy;
        dVar3 = DAT_007881a0 * dVar2;
        fontsizes[0] = (int)(DAT_00788190 * dVar2);
        dVar4 = DAT_007881a8 * dVar2;
        fontsizes[1] = (int)dVar3;
        dVar3 = DAT_007881b0 * dVar2;
        dVar2 = dVar2 * DAT_007881b8;
        fontsizes[2] = (int)dVar4;
        fontsizes[3] = (int)dVar3;
        fontsizes[4] = (int)dVar2;
    } else {
        if (toggle) {
            ofToggleFullscreen();
        }
        fontsizes[0] = 0xc;
        fontsizes[1] = 0x19;
        fontsizes[2] = 0x26;
        fontsizes[3] = 0x33;
        fontsizes[4] = 0x3a;
    }
    initfont();
    gVar1 = g[0x14];
    transformflag = gVar1;
    if (gVar1 == (char)0x0) {
        ofShowCursor();
        return;
    }
    ofHideCursor();
    return;
}
