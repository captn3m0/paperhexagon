// HUD text measurement. Fonts are five ofTrueTypeFont sizes in an inline array
// (stride 0x168) at +0x2170; `size` (1..5) selects one, anything else uses the
// first. In 3D/screen mode (+0x40) widths are divided back by sx (+0x20) so the
// caller works in unscaled game coordinates.
static ofTrueTypeFont *gfx_font(char *self, int size) {
    int i = (size >= 1 && size <= 5) ? size - 1 : 0;
    return reinterpret_cast<ofTrueTypeFont *>(self + 0x2170 + (long)i * 0x168);
}

int graphicsclass::len(std::string txt, int size) {
    char *self = reinterpret_cast<char *>(this);
    float w = gfx_font(self, size)->stringWidth(txt);
    if (self[0x40] == 0)
        return (int)w;
    return (int)((double)w / *reinterpret_cast<double *>(self + 0x20));
}

int graphicsclass::len_texture(std::string txt, int size) {
    return (int)gfx_font(reinterpret_cast<char *>(this), size)->stringWidth(txt);
}

int graphicsclass::hig(std::string txt, int size) {
    return (int)gfx_font(reinterpret_cast<char *>(this), size)->stringHeight(txt);
}

// Load the five HUD font sizes (a single TTF re-loaded at the pixel sizes that
// updategraphicsmode stored at +0x44..0x54), then give them all a fixed space.
void graphicsclass::initfont() {
    char *self = reinterpret_cast<char *>(this);
    ofLog(OF_LOG_NOTICE, "loadFont");
    for (int i = 0; i < 5; i++) {
        ofTrueTypeFont *f = reinterpret_cast<ofTrueTypeFont *>(self + 0x2170 + (long)i * 0x168);
        int size = *reinterpret_cast<int *>(self + 0x44 + (long)i * 4);
        f->loadFont(ofToDataPath("data/bumpitup.ttf", false), size, true, false, false, 0.3f, 0);
    }
    ofLog(OF_LOG_NOTICE, "loadFont - done");
    for (int i = 0; i < 5; i++)
        reinterpret_cast<ofTrueTypeFont *>(self + 0x2170 + (long)i * 0x168)->setSpaceSize(0.4f);
    // Orig also tightens the glyph advance to 0.99 (letterSpacing); without
    // this HUD widths come out ~2px wide, perturbing gameclass len() reads.
    for (int i = 0; i < 5; i++)
        reinterpret_cast<ofTrueTypeFont *>(self + 0x2170 + (long)i * 0x168)->setLetterSpacing(0.99f);
}

static int clamp255(int v) { return v < 0 ? 0 : (v > 255 ? 255 : v); }

// map a game-space (x,y) to screen space when the 3D/screen transform is active
static void gfx_project(char *self, int &x, int &y) {
    if (self[0x40] != 0) {
        double sx = *reinterpret_cast<double *>(self + 0x20);
        double sy = *reinterpret_cast<double *>(self + 0x28);
        double ox = *reinterpret_cast<double *>(self + 0x30);
        double oy = *reinterpret_cast<double *>(self + 0x38);
        x = (int)((double)(int)((double)x * sx) + ox);
        y = (int)((double)(int)((double)y * sy) + oy);
    }
}

// draw HUD text with font size 1, optionally centered on the layout origin (+0x8).
void graphicsclass::print(int x, int y, std::string txt, int r, int g, int b, bool centered) {
    char *self = reinterpret_cast<char *>(this);
    ofSetColor(clamp255(r), clamp255(g), clamp255(b));
    if (centered)
        x += *reinterpret_cast<int *>(self + 8) - len(txt, 1) / 2;
    y += 4;
    gfx_project(self, x, y);
    int baseline = hig("X", 1);
    gfx_font(self, 1)->drawString(txt, (float)x, (float)(y + baseline));
}

// draw HUD text at a selectable font size (2..5); like print but the baseline is
// the actual text height. Size 2 uses a slightly larger vertical offset in 3D.
void graphicsclass::bigprint(int x, int y, std::string txt, int r, int g, int b,
                             bool centered, int size) {
    char *self = reinterpret_cast<char *>(this);
    ofSetColor(clamp255(r), clamp255(g), clamp255(b));
    if (size < 2 || size > 5)
        return;
    if (centered)
        x += *reinterpret_cast<int *>(self + 8) - len(txt, size) / 2;
    if (size == 2 && self[0x40] != 0) {
        double sx = *reinterpret_cast<double *>(self + 0x20);
        double sy = *reinterpret_cast<double *>(self + 0x28);
        double ox = *reinterpret_cast<double *>(self + 0x30);
        double oy = *reinterpret_cast<double *>(self + 0x38);
        x = (int)((double)(int)((double)x * sx) + ox);
        y = (int)((double)(int)((double)(y + 5) * sy) + oy);
    } else {
        y += 4;
        gfx_project(self, x, y);
    }
    int baseline = hig(txt, size);
    gfx_font(self, size)->drawString(txt, (float)x, (float)(y + baseline));
}

// Lay out the on-screen timer/score using pre-rendered digit textures (0..9 at
// +0x14080, stride 0x50). Split the value into digits, compute the right-aligned
// origin, then position each digit texture (projected in 3D mode).
void graphicsclass::updatetimer(int value) {
    char *self = reinterpret_cast<char *>(this);
    std::string &s = *reinterpret_cast<std::string *>(self + 0x2140);
    s = ofToString(value);
    int n = (int)s.length();
    *reinterpret_cast<int *>(self + 0x14718) = n;

    int *digit = reinterpret_cast<int *>(self + 0x146c8);
    if (n == 1) {
        digit[0] = value;
    } else {
        digit[0] = value % 10;
        digit[1] = (value / 10) % 10;
        for (int k = 0; k < n - 2; k++)                 // hundreds and up
            digit[2 + k] = (value / *reinterpret_cast<int *>(self + (long)k * 4 + 0x14724)) % 10;
    }

    int width  = *reinterpret_cast<int *>(self + 0x00);
    int margin = *reinterpret_cast<int *>(self + 0xb8);
    float origin = (float)((width - margin - len(s, 2)) - 4);
    *reinterpret_cast<float *>(self + 0x14838) = origin;

    n = *reinterpret_cast<int *>(self + 0x14718);
    for (int i = 0; i < n; i++) {
        int di = (n - 1) - i;                            // draw most-significant first
        int spacing = *reinterpret_cast<int *>(self + 0xc0);
        float x = (float)((spacing + 1) * i) + origin;
        ofTexture *t = reinterpret_cast<ofTexture *>(self + (long)digit[di] * 0x50 + 0x14080);
        if (self[0x40] == 0) {
            t->draw(x, 6.0f);
        } else {
            double sx = *reinterpret_cast<double *>(self + 0x20);
            double sy = *reinterpret_cast<double *>(self + 0x28);
            double ox = *reinterpret_cast<double *>(self + 0x30);
            double oy = *reinterpret_cast<double *>(self + 0x38);
            t->draw((float)((double)x * sx + ox), (float)(6.0 * sy + oy));
        }
    }
}

// Store one HUD string (array @0x143a0) and pre-render it into its cached
// texture (array @0x12460) by drawing it and grabbing the screen region. Runs
// once, gated by the +0x14844 flag.
void graphicsclass::setgametext(int idx, std::string txt) {
    char *self = reinterpret_cast<char *>(this);
    if (self[0x14844] != 0)
        return;
    *reinterpret_cast<std::string *>(self + (long)idx * 8 + 0x143a0) = txt;
    ofTexture *tex = reinterpret_cast<ofTexture *>(self + (long)idx * 0x50 + 0x12460);
    if (self[0x40] == 0) {
        print(0xf, 2, txt, 0xff, 0xff, 0xff, false);
        int h = hig(txt, 1);
        int w = len_texture(txt, 1);
        tex->loadScreenData(0xf, 6, w + 2, h + 2);
    } else {
        print(0, -4, txt, 0xff, 0xff, 0xff, false);
        int h = hig(txt, 1);
        int w = len_texture(txt, 1);
        int ox = (int)*reinterpret_cast<double *>(self + 0x30);
        int oy = (int)*reinterpret_cast<double *>(self + 0x38);
        tex->loadScreenData(ox, oy, w + 2, h + 2);
    }
    self[0x14844] = 1;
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
