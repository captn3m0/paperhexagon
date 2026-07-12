// HUD text measurement. Fonts are five ofTrueTypeFont sizes in the fonts[5]
// array; `size` (1..5) selects one, anything else uses the first. In 3D/screen
// mode (transformflag) widths are divided back by sx so the caller works in
// unscaled game coordinates.
static ofTrueTypeFont *gfx_font(graphicsclass *self, int size) {
    int i = (size >= 1 && size <= 5) ? size - 1 : 0;
    return &self->fonts[i];
}

int graphicsclass::len(std::string txt, int size) {
    float w = gfx_font(this, size)->stringWidth(txt);
    if (transformflag == 0)
        return (int)w;
    return (int)((double)w / sx);
}

int graphicsclass::len_texture(std::string txt, int size) {
    return (int)gfx_font(this, size)->stringWidth(txt);
}

int graphicsclass::hig(std::string txt, int size) {
    return (int)gfx_font(this, size)->stringHeight(txt);
}

// Load the five HUD font sizes (a single TTF re-loaded at the pixel sizes that
// updategraphicsmode stored in fontsizes[]), then give them all a fixed space.
void graphicsclass::initfont() {
    ofLog(OF_LOG_NOTICE, "loadFont");
    for (int i = 0; i < 5; i++) {
        fonts[i].loadFont(ofToDataPath("data/bumpitup.ttf", false), fontsizes[i], true, false, false, 0.3f, 0);
    }
    ofLog(OF_LOG_NOTICE, "loadFont - done");
    for (int i = 0; i < 5; i++)
        fonts[i].setSpaceSize(0.4f);
    // Orig also tightens the glyph advance to 0.99 (letterSpacing); without
    // this HUD widths come out ~2px wide, perturbing gameclass len() reads.
    for (int i = 0; i < 5; i++)
        fonts[i].setLetterSpacing(0.99f);
}

static int clamp255(int v) { return v < 0 ? 0 : (v > 255 ? 255 : v); }

// map a game-space (x,y) to screen space when the 3D/screen transform is active
static void gfx_project(graphicsclass *self, int &x, int &y) {
    if (self->transformflag != 0) {
        x = (int)((double)(int)((double)x * self->sx) + self->ox);
        y = (int)((double)(int)((double)y * self->sy) + self->oy);
    }
}

// draw HUD text with font size 1, optionally centered on the layout origin.
void graphicsclass::print(int x, int y, std::string txt, int r, int g, int b, bool centered) {
    ofSetColor(clamp255(r), clamp255(g), clamp255(b));
    if (centered)
        x += gfield_8 - len(txt, 1) / 2;
    y += 4;
    gfx_project(this, x, y);
    int baseline = hig("X", 1);
    gfx_font(this, 1)->drawString(txt, (float)x, (float)(y + baseline));
}

// draw HUD text at a selectable font size (2..5); like print but the baseline is
// the actual text height. Size 2 uses a slightly larger vertical offset in 3D.
void graphicsclass::bigprint(int x, int y, std::string txt, int r, int g, int b,
                             bool centered, int size) {
    ofSetColor(clamp255(r), clamp255(g), clamp255(b));
    if (size < 2 || size > 5)
        return;
    if (centered)
        x += gfield_8 - len(txt, size) / 2;
    if (size == 2 && transformflag != 0) {
        x = (int)((double)(int)((double)x * sx) + ox);
        y = (int)((double)(int)((double)(y + 5) * sy) + oy);
    } else {
        y += 4;
        gfx_project(this, x, y);
    }
    int baseline = hig(txt, size);
    gfx_font(this, size)->drawString(txt, (float)x, (float)(y + baseline));
}

// Lay out the on-screen timer/score using pre-rendered digit textures (bigtexts,
// stride 0x50). Split the value into digits, compute the right-aligned origin,
// then position each digit texture (projected in 3D mode).
void graphicsclass::updatetimer(int value) {
    timerstr = ofToString(value);
    int n = (int)timerstr.length();
    timer_ndigits = n;

    int *digit = digit_a;
    if (n == 1) {
        digit[0] = value;
    } else {
        digit[0] = value % 10;
        digit[1] = (value / 10) % 10;
        for (int k = 0; k < n - 2; k++)                 // hundreds and up
            digit[2 + k] = (value / powers[2 + k]) % 10;
    }

    int width  = gfield_0;
    int margin = gfield_b8;
    float origin = (float)((width - margin - len(timerstr, 2)) - 4);
    *(float *)((char *)this + 0x14838) = origin;        // scratch @hud[2].x

    n = timer_ndigits;
    for (int i = 0; i < n; i++) {
        int di = (n - 1) - i;                            // draw most-significant first
        int spacing = gfield_c0;
        float x = (float)((spacing + 1) * i) + origin;
        ofTexture *t = &bigtexts[digit[di]];
        if (transformflag == 0) {
            t->draw(x, 6.0f);
        } else {
            t->draw((float)((double)x * sx + ox), (float)(6.0 * sy + oy));
        }
    }
}

// Store one HUD string (gametext) and pre-render it into its cached texture
// (texts) by drawing it and grabbing the screen region. Runs once, gated by the
// flag14844 one-shot.
void graphicsclass::setgametext(int idx, std::string txt) {
    if (flag14844 != 0)
        return;
    gametext[idx] = txt;
    ofTexture *tex = &texts[idx];
    if (transformflag == 0) {
        print(0xf, 2, txt, 0xff, 0xff, 0xff, false);
        int h = hig(txt, 1);
        int w = len_texture(txt, 1);
        tex->loadScreenData(0xf, 6, w + 2, h + 2);
    } else {
        print(0, -4, txt, 0xff, 0xff, 0xff, false);
        int h = hig(txt, 1);
        int w = len_texture(txt, 1);
        int ox_ = (int)ox;
        int oy_ = (int)oy;
        tex->loadScreenData(ox_, oy_, w + 2, h + 2);
    }
    flag14844 = 1;
}

// right-aligned variants: shift left by the text width, then print/bigprint.
void graphicsclass::rprint(int x, int y, std::string txt, int r, int g, int b) {
    x -= len(txt, 1);
    print(x, y, txt, r, g, b, false);
}

void graphicsclass::rbigprint(int x, int y, std::string txt, int r, int g, int b,
                              bool centered, int size) {
    x -= len(txt, size);
    bigprint(x, y, txt, r, g, b, centered, size);
}
