// Release every cached-text texture: the three ofTexture member arrays
// holding small text (27 of the 30 slots), digit/glyph (60), and big-text
// (10) strips.
void graphicsclass::clearcache() {
    for (int i = 0; i < 27; i++)
        texts[i].clear();
    for (int i = 0; i < 60; i++)
        glyphs[i].clear();
    for (int i = 0; i < 10; i++)
        bigtexts[i].clear();
}
