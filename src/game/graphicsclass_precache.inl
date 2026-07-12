// Warm the text-texture cache: fill the gametext slots (@0x143a0, stride 8) with
// the widest example string for each HUD element and pre-render every one into
// its ofTexture (@0x12460) so later draws never re-rasterise mid-frame.
void graphicsclass::precache(helpclass &) {
    // Clear the "precache pending" guard that superhex::gamerender tests
    // (superhex+0x1e634 == graphicsclass+0x1245c) so precache runs exactly
    // once; and reset the setgametext render gate (+0x14844).
    ((char*)this)[0x1245c] = 0;
    flag14844 = 0;
    static const char *const labels[27] = {
        "TIME", "HYPER MODE", "NEW RECORD", "BEST: 99999:59", "LEVEL UP", "LEVEL UP",
        "POINT", "LINE", "TRIANGLE", "SQUARE", "PENTAGON", "HEXAGON", "FPS: 9999",
        "NEW RECORD", "POINT", "LINE", "TRIANGLE", "SQUARE", "PENTAGON", "HEXAGON",
        "NEW RECORD", "POINT", "LINE", "TRIANGLE", "SQUARE", "PENTAGON", "HEXAGON",
    };
    for (int i = 0; i < 27; i++)
        gametext[i] = labels[i];
    field_146c0 = 4;    // NEW RECORD slot marker
    field_146c4 = 6;

    for (int i = 0; i < 27; i++) {
        std::string &s = gametext[i];
        print(0, 0, s, 0xff, 0xff, 0xff, false);
        int w = len_texture(s, 1);
        int h = hig(s, 1);
        ofTexture *tex = (&texts[i]);
        if (transformflag == 0)
            tex->loadScreenData(0, 0, w + 2, h + 2);
        else
            tex->loadScreenData((int)ox,
                                (int)oy, w + 2, h + 2);
    }

    // reset the timer origin and build the base-10 place-value table
    // (10^i, i=0..29) that updatetimer reads from +0x14724 (= +0x1471c + 8).
    *(int*)((char*)this + 0x14838) = 0;
    *(int*)((char*)this + 0x1483c) = 0;
    for (int i = 0; i < 30; i++)
        powers[i] = (int)powf(10.0f, (float)i);
    flag14844 = 0;
}
