// Warm the text-texture cache: fill the gametext slots (@0x143a0, stride 8) with
// the widest example string for each HUD element and pre-render every one into
// its ofTexture (@0x12460) so later draws never re-rasterise mid-frame.
void graphicsclass::precache(helpclass &) {
    char *self = reinterpret_cast<char *>(this);
    // Clear the "precache pending" guard that superhex::gamerender tests
    // (superhex+0x1e634 == graphicsclass+0x1245c) so precache runs exactly
    // once; and reset the setgametext render gate (+0x14844).
    self[0x1245c] = 0;
    self[0x14844] = 0;
    static const char *const labels[27] = {
        "TIME", "HYPER MODE", "NEW RECORD", "BEST: 99999:59", "LEVEL UP", "LEVEL UP",
        "POINT", "LINE", "TRIANGLE", "SQUARE", "PENTAGON", "HEXAGON", "FPS: 9999",
        "NEW RECORD", "POINT", "LINE", "TRIANGLE", "SQUARE", "PENTAGON", "HEXAGON",
        "NEW RECORD", "POINT", "LINE", "TRIANGLE", "SQUARE", "PENTAGON", "HEXAGON",
    };
    for (int i = 0; i < 27; i++)
        *reinterpret_cast<std::string *>(self + 0x143a0 + (long)i * 8) = labels[i];
    *reinterpret_cast<int *>(self + 0x146c0) = 4;    // NEW RECORD slot marker
    *reinterpret_cast<int *>(self + 0x146c4) = 6;

    for (int i = 0; i < 27; i++) {
        std::string &s = *reinterpret_cast<std::string *>(self + 0x143a0 + (long)i * 8);
        print(0, 0, s, 0xff, 0xff, 0xff, false);
        int w = len_texture(s, 1);
        int h = hig(s, 1);
        ofTexture *tex = reinterpret_cast<ofTexture *>(self + (long)i * 0x50 + 0x12460);
        if (self[0x40] == 0)
            tex->loadScreenData(0, 0, w + 2, h + 2);
        else
            tex->loadScreenData((int)*reinterpret_cast<double *>(self + 0x30),
                                (int)*reinterpret_cast<double *>(self + 0x38), w + 2, h + 2);
    }

    // reset the timer origin and build the base-10 place-value table
    // (10^i, i=0..29) that updatetimer reads from +0x14724 (= +0x1471c + 8).
    *reinterpret_cast<int *>(self + 0x14838) = 0;
    *reinterpret_cast<int *>(self + 0x1483c) = 0;
    for (int i = 0; i < 30; i++)
        *reinterpret_cast<int *>(self + 0x1471c + (long)i * 4) = (int)powf(10.0f, (float)i);
    self[0x14844] = 0;
}
