// graphicsclass construction/destruction. The nontrivial members (timer
// string, 5 fonts, the tri/hud staging vectors, three texture arrays, 100
// gametext strings, rect) are real members of graphicsclass (see
// graphicsclass.h), so the compiler emits their construction (in declaration
// order, with EH cleanup landing pads — the texture arrays are cleaned up
// through the virtual dtor) and destruction (reverse order) implicitly,
// exactly like the original; the ofVec3f default ctors of tri/hud are the 9
// zero stores at 0x12438/0x14820. The batch renderer is heap allocated in
// the body and never freed — the original leaks it.

graphicsclass::graphicsclass() {
    vcount = 0;                                                    // 0x87e8
    index_count = 0;                                               // 0x87ec
    for (int i = 0; i < 10; i++) {                                 // digit layout arrays
        digit_a[i] = 0;
        digit_b[i] = -1;
    }
    timer_val = -1;                                                // 0x2148
    this->changepal_flag = 0;
    (*(int *)((char*)this + 0x29f4)) = 0;
    this->changepal_val = 0;
    ((char*)this)[0x29fc] = 0;
    this->fully_detached = 0;
    (*(long *)((char*)this + 0x2a10)) = 0x3fdeaee8744b05f0LL; // default aspect (~0.4823)
    batch = new ofxShapeBatchRenderer(SBR_TRIANGLE, 1000, 1);
    hudint0 = -1;
    hudint1 = -1;
    hudint2 = -1;
    flag14845 = 0;
}

graphicsclass::~graphicsclass() {
}
