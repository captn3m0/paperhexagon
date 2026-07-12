// Shims that let the Ghidra-decompiled .inl bodies call gameclass draw methods
// on a `char *self` (gameclass) with a `char *g` (graphicsclass). Defined once,
// after the real method definitions, so ordinary member calls are unaffected.
#define GC(s) static_cast<gameclass *>(static_cast<void *>(s))
#define GX(g) (*static_cast<graphicsclass *>(static_cast<void *>(g)))

static void drawbox(char *s, char *g, int a, int b, int c, int d, int e, int f) { GC(s)->drawbox(GX(g), a, b, c, d, e, f); }
static void drawline(char *s, char *g, int a, int b, int c, int d, int e) { GC(s)->drawline(GX(g), a, b, c, d, e); }
static void drawrealline(char *s, char *g, int a, int b, int c, int d, int e, int f, int h, int i, int j) { GC(s)->drawrealline(GX(g), a, b, c, d, e, f, h, i, j); }
static void drawguipoly(char *s, char *g, int a, int b, int c, int d, int e, int f, int h, int i) { GC(s)->drawguipoly(GX(g), a, b, c, d, e, f, h, i); }
static void drawlevel(char *s, char *g, int a, int b, int c, int d, int e) { GC(s)->drawlevel(GX(g), a, b, c, d, e); }
static void drawskewpoly_left(char *s, char *g, int a, int b, int c, int d) { GC(s)->drawskewpoly_left(GX(g), a, b, c, d); }
static void drawskewpoly_right(char *s, char *g, int a, int b, int c, int d) { GC(s)->drawskewpoly_right(GX(g), a, b, c, d); }
static void drawskewpoly_center(char *s, char *g, int a, int b, int c, int d, int e) { GC(s)->drawskewpoly_center(GX(g), a, b, c, d, e); }
static void drawskewpoly_center_button(char *s, char *g, int a, int b, int c, int d, int e) { GC(s)->drawskewpoly_center_button(GX(g), a, b, c, d, e); }
static void drawleftbutton(char *s, char *g, int a, int b, bool c) { GC(s)->drawleftbutton(GX(g), a, b, c); }
static void drawrightbutton(char *s, char *g, int a, int b, bool c) { GC(s)->drawrightbutton(GX(g), a, b, c); }
