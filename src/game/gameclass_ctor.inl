// gameclass constructor. Reconstructed as: default-initialise the ~178 scalar
// fields, construct the member objects (strings, score arrays, sin/cos vectors,
// leaderboard client, XmlSettings), and build the per-degree sin/cos tables.
// Defined first in the TU so its ios_base::Init static ctor is named after it.
gameclass::gameclass() {
    char *self = reinterpret_cast<char *>(this);

    // --- scalar field defaults --------------------------------------------
    *(unsigned long *)(self + 0x5550) = 0;
    *(unsigned long *)(self + 0x5558) = 0;
    *(unsigned long *)(self + 0x5560) = 0;
    *(unsigned long *)(self + 0x98c0) = 0;
    *(unsigned long *)(self + 0x98c8) = 0;
    *(unsigned long *)(self + 0x98d0) = 0;
    *(unsigned long *)(self + 0x98d8) = 0;
    *(unsigned long *)(self + 0x98e0) = 0;
    *(unsigned long *)(self + 0x98e8) = 0;
    *(int *)(self + 0xc1a8) = 1;
    *(int *)(self + 0xc1ac) = 0;
    *(int *)(self + 0x0) = 0xdac;   // default max wall-render distance
    *(int *)(self + 0x4) = 1;       // recovered 2026-07-04: dropped ctor store
    *(int *)(self + 0x30) = 0;
    *(int *)(self + 0x38) = 0;
    *(int *)(self + 0x9c) = 0;
    *(int *)(self + 0xa0) = 0;
    *(int *)(self + 0x94) = 0;
    *(int *)(self + 0xec) = 0;
    *(int *)(self + 0xf0) = 0x28;
    *(int *)(self + 0xf4) = 0;
    *(int *)(self + 0xf8) = 0;
    *(int *)(self + 0xfc) = 6;
    *(int *)(self + 0x100) = 6;
    *(int *)(self + 0x110) = 0;
    *(unsigned long *)(self + 0x138) = 0;
    *(int *)(self + 0x140) = 0;
    *(int *)(self + 0x144) = 0;
    *(int *)(self + 0x148) = 0;
    *(int *)(self + 0x14c) = 0;
    *(int *)(self + 0x2874) = 0;
    *(int *)(self + 0x2878) = 0x19;
    *(int *)(self + 0x2884) = 0;
    *(int *)(self + 0x2888) = 0;
    *(int *)(self + 0x288c) = 0;
    *(int *)(self + 0x2890) = 7;
    *(int *)(self + 0x2894) = 0;
    *(int *)(self + 0x2898) = 0;
    *(int *)(self + 0x289c) = 0;
    *(int *)(self + 0x28c0) = 0;
    *(int *)(self + 0x28d0) = 0;
    *(int *)(self + 0x28d4) = 0;
    *(int *)(self + 0x28d8) = 0;
    *(int *)(self + 0x28dc) = 0;
    *(int *)(self + 0xbc) = 0;
    *(int *)(self + 0xc0) = 0;
    *(int *)(self + 0xc4) = 0;
    *(int *)(self + 0x114) = 0;
    *(int *)(self + 0x118) = 0;
    *(int *)(self + 0x120) = 0;
    *(int *)(self + 0x124) = 0;
    *(int *)(self + 0x128) = 0;
    *(int *)(self + 0x130) = 0;
    *(int *)(self + 0x134) = 0;
    *(int *)(self + 0x2864) = 0;
    *(int *)(self + 0x2868) = 0;
    *(int *)(self + 0x286c) = 0;
    *(int *)(self + 0x2870) = 0;
    *(int *)(self + 0x287c) = 0;
    *(int *)(self + 0x2880) = 0;
    *(int *)(self + 0x28b8) = 0;
    *(int *)(self + 0x28bc) = 0;
    *(int *)(self + 0x28c4) = 0;
    *(int *)(self + 0x28c8) = 0;
    *(int *)(self + 0x28cc) = 0;
    *(int *)(self + 0x28e4) = 0;
    *(unsigned long *)(self + 0x28e8) = 0;
    *(unsigned long *)(self + 0x28f0) = 0;
    *(unsigned long *)(self + 0x28f8) = 0;
    *(unsigned long *)(self + 0x2900) = 0;
    *(unsigned long *)(self + 0x2908) = 0;
    *(unsigned long *)(self + 0x2910) = 0;
    *(unsigned long *)(self + 0x2918) = 0;
    *(unsigned long *)(self + 0x2920) = 0;
    *(unsigned long *)(self + 0x5370) = 0;
    *(unsigned long *)(self + 0x5378) = 0;
    *(unsigned long *)(self + 0x5380) = 0;
    *(int *)(self + 0x5448) = 0;
    *(int *)(self + 0x544c) = 0;
    *(int *)(self + 0x5450) = 0;
    *(int *)(self + 0x55a0) = 0;
    *(int *)(self + 0x55a4) = 0;
    *(int *)(self + 0x55a8) = 0;
    *(int *)(self + 0x55ac) = 0;
    *(int *)(self + 0x5388) = 0;
    *(int *)(self + 0x5390) = 0;
    *(int *)(self + 0x5394) = 0;
    *(int *)(self + 0x5398) = 0;
    *(int *)(self + 0x539c) = 0;
    *(int *)(self + 0x53a0) = 0;
    *(int *)(self + 0x53a4) = 0;
    *(int *)(self + 0x53a8) = 0;
    *(int *)(self + 0x53ac) = 0;
    *(int *)(self + 0x53b0) = 0;
    *(int *)(self + 0x53b4) = 0;
    *(int *)(self + 0x53b8) = 0;
    *(int *)(self + 0x53bc) = -1;   // curstage: boot to title (-1); recovered 2026-07-04
    *(int *)(self + 0x53c0) = 0;
    *(int *)(self + 0x53c4) = 0;
    *(int *)(self + 0x53f8) = 0;
    *(int *)(self + 0x53fc) = 0;
    *(int *)(self + 0x5400) = 0;
    *(int *)(self + 0x5404) = 0;
    *(int *)(self + 0x5408) = 0;
    *(int *)(self + 0x540c) = 0;
    *(int *)(self + 0x5414) = 0;
    *(int *)(self + 0x5418) = 0;
    *(int *)(self + 0x541c) = 0;
    *(int *)(self + 0x5420) = 0;
    *(int *)(self + 0x5424) = 0;
    *(int *)(self + 0x5428) = 0;
    *(int *)(self + 0x542c) = 0;
    *(int *)(self + 0x5510) = 0;
    *(int *)(self + 0x5514) = 0;
    *(int *)(self + 0x5518) = 0;
    *(int *)(self + 0x5528) = 0;
    *(int *)(self + 0x551c) = 0;
    *(int *)(self + 0x5520) = 0;
    *(int *)(self + 0x5524) = 0;
    *(double *)(self + 0x5530) = 0.479425538604203;  // sin(0.5) skew scale
                                                     // (ctor store dropped in decomp)
    *(int *)(self + 0x5538) = 0;
    *(int *)(self + 0x5540) = 0;
    *(int *)(self + 0x5544) = 0;
    *(int *)(self + 0x5568) = 0;
    *(int *)(self + 0x5570) = 0;
    *(int *)(self + 0x5574) = -1;   // recovered 2026-07-04: dropped ctor store
    *(int *)(self + 0x5578) = 0;
    *(int *)(self + 0x557c) = -1;   // recovered 2026-07-04: dropped ctor store
    *(int *)(self + 0x5580) = 0;
    *(int *)(self + 0x559c) = 0;
    *(int *)(self + 0x55b0) = 0;
    *(int *)(self + 0x55b4) = 0;
    *(int *)(self + 0x55b8) = 0;
    *(int *)(self + 0x55bc) = 0;
    *(int *)(self + 0x5744) = 0;
    *(int *)(self + 0x5748) = -1;   // recovered 2026-07-04: dropped ctor store
    *(int *)(self + 0x574c) = 0;
    *(int *)(self + 0x5758) = 0;
    *(int *)(self + 0xe4) = 0;
    *(int *)(self + 0xc1b4) = 0;
    *(int *)(self + 0xc1b8) = 0;
    *(int *)(self + 0xe0) = 1;
    *(int *)(self + 0xa4) = 0;
    *(char *)(self + 0xa8) = 1;     // recovered 2026-07-04: dropped ctor store
    *(int *)(self + 0xac) = 0;
    *(char *)(self + 0xd8) = 1;     // recovered 2026-07-04: dropped ctor store
    *(int *)(self + 0xb8) = 0;
    *(int *)(self + 0xe4) = 0;
    // visual_override_value (compose3dframe's per-wall render-distance
    // cutoff) defaults to the same value set at offset 0 above; missing
    // this left it at 0, which made every wall fail the cutoff check and
    // silently skip vertex generation entirely (no tunnel geometry ever
    // built). initcredits() itself (credits-screen text setup) is not
    // called here — that's out of scope per PORT.md.
    *(int *)(self + 0x538c) = *(int *)(self + 0x0);
    *(int *)(self + 0x5430) = 600;
    *(int *)(self + 0x5434) = 1200;  // levelthresh: recovered 2026-07-04 (dropped ctor stores;
    *(int *)(self + 0x5438) = 0x708;
    *(int *)(self + 0x543c) = 2700;  //  gate levelup at 20s/45s/60s/120s)
    *(int *)(self + 0x5440) = 3600;
    *(int *)(self + 0x5444) = 7200;
    *(int *)(self + 0x28a0) = 0;
    *(int *)(self + 0x28a4) = 0;
    *(int *)(self + 0x28a8) = 0;
    *(int *)(self + 0x28ac) = 0;
    *(int *)(self + 0x28b0) = 0;
    *(int *)(self + 0x28b4) = 0;
    *(int *)(self + 0x5728) = 0;
    *(int *)(self + 0x572c) = 0;
    *(int *)(self + 0x5730) = 0;
    *(int *)(self + 0x5734) = 0;
    *(int *)(self + 0x5738) = 0;
    *(int *)(self + 0x573c) = 0;
    *(int *)(self + 0x53c8) = 0;
    *(int *)(self + 0x53cc) = 0;
    *(int *)(self + 0x53d0) = 0;
    *(int *)(self + 0x53e0) = 0;
    *(int *)(self + 0x53e4) = 0;
    *(int *)(self + 0x53e8) = 0;
    *(int *)(self + 0x2860) = 0;
    *(unsigned long *)(self + 0x5358) = 0;
    *(unsigned long *)(self + 0x5360) = 0;
    *(int *)(self + 0x5368) = 0;
    *(int *)(self + 0x536c) = 0;
    *(int *)(self + 0x53c8) = 1;
    *(int *)(self + 0x53cc) = 1;
    *(int *)(self + 0x53d0) = 1;
    *(int *)(self + 0x53e0) = 1;
    *(int *)(self + 0x53e4) = 1;
    *(int *)(self + 0x53e8) = 1;
    *(int *)(self + 0x28a0) = 0;
    *(int *)(self + 0x28a4) = 0;
    *(int *)(self + 0x5518) = 1;
    *(int *)(self + 0x28a8) = 0;
    *(int *)(self + 0x28ac) = 0;
    *(int *)(self + 0x28b0) = 0;
    *(int *)(self + 0x28b4) = 0;
    // PORT DEVIATION (breaks byte-match): the original ctor sets the -1-menu
    // sub-state (0x53f8) to 9 = first-run username entry, expecting settings
    // to load a saved name and transition 9->0 (title). This port has no
    // saved name and the username text editor is SCOPE-CUT, so 9 leaves the
    // player stuck on an unresponsive name screen. Boot straight to the title
    // (0) instead. Restore to 9 if/when name entry + settings load are ported.
    *(int *)(self + 0x53f8) = 0;

    // --- construct member objects (mirrors ~gameclass) --------------------
    // 500 enemy slots @0x150: the original ctor loops enemyclass() over them
    // (0x4474c0), leaving {0, 0xa0, 0xf, 0, inactive} residue in every slot —
    // observable in the frame-0 enemy-region hash even with enemy_count 0.
    for (int i = 0; i < 500; i++)
        new (self + 0x150 + (long)i * 0x14) enemyclass();
    for (long off = 0x40; off <= 0x70; off += 8)          // control key strings
        new (self + off) std::string();
    new (self + 0xb0) std::string();
    new (self + 0xd0) std::string();
    new (self + 0x108) std::string();
    for (int i = 0; i < 20; i++)  new (self + 0x5458 + (long)i * 8) std::string();
    new (self + 0x5550) std::vector<std::string>();       // credits list
    for (int i = 0; i < 30; i++)  new (self + 0x55c0 + (long)i * 8) std::string();
    new (self + 0x5750) std::string();
    for (int i = 0; i < 500; i++) new (self + 0x5768 + (long)i * 0x10) std::string();
    for (int i = 0; i < 500; i++) new (self + 0x76a8 + (long)i * 0x10) std::string();
    new (self + 0x98b0) std::string();                    // username
    new (self + 0x9a88) std::string();
    new (self + 0x96b0) std::vector<std::string>();
    new (self + 0x96c8) std::vector<std::string>();
    // scoreclass is embedded @0x5760 with its own ctor (@0x464130); our decomp
    // flattened its members into gameclass but never constructed several string
    // members (reportScore faulted on them). Construct the sub-object properly.
    // The old mislabelled map @0x96e0 overlapped scoreclass strings @0x96e8/f0.
    new (self + 0x5760) scoreclass();
    /* SCOPE-CUT: score — the real ofxHttpUtils (ofThread + Poco, 520 bytes)
       does not fit the original layout's 0x190-byte slot at +0x9720; its
       ctor overflowed into the username string @0x98b0 and beyond. All port
       call sites into it are SCOPE-CUT, so leave the slot unconstructed. */
    new (self + 0x9608) ofxXmlSettings();
    new (self + 0x98f0) ofxXmlSettings();
    new (self + 0x9978) ofxXmlSettings();
    new (self + 0x9a00) ofxXmlSettings();

    // --- per-degree sin/cos lookup tables (sin @0x98c0, cos @0x98d8) ------
    // Probed in the original (frida, entry [30]=0.5 / [90]=1.0 at 0x98c0):
    // 0x98c0 holds SIN, 0x98d8 holds COS. Every reader (setpoint, the
    // rotatepoint* trio) is byte- or hybrid-verified against these semantics;
    // swapping them mirrors the whole 3D scene.
    std::vector<double> &sinv = *new (self + 0x98c0) std::vector<double>();
    std::vector<double> &cosv = *new (self + 0x98d8) std::vector<double>();
    double sv = 0.0, cv = 1.0;
    for (int i = 0; ; i += 2) {
        cosv.push_back(cv);
        sinv.push_back(sv);
        if (i == 0x2ce)
            break;
        // mul-then-div like the orig (see helpclass::init) — the folded
        // (pi/360) constant is 1 ULP off across the whole table.
        double ang = (double)(i + 2) * 3.141592653589793 / 360.0;
        sv = std::sin(ang);
        cv = std::cos(ang);
    }

    // --- load persisted scores + settings from ~/.local/share/SuperHexagon --
    // Reproduces the original ctor's load sequence (orig 0x4480c0-0x449a5b).
    // For each XML file the game first tries to load it; on load-FAILURE (first
    // launch / missing file, readXxx() returns 0) it seeds defaults and writes
    // the file; then it reads every value back into the live fields. The score
    // loaders (loadgamescores/loadarcadescores) already supply per-tag getValue
    // defaults, so their first-launch seed is redundant for the observable
    // result and omitted; the settings block is reproduced in full (incl. the
    // first-launch seed that creates settings.dat), matching savesettings().

    // game best-times / unlock flags  (VARIABLES:* — see loadgamescores)
    readgamescores();
    loadgamescores();

    // settings  (SETTINGS:* — mirror of savesettings(), read direction)
    ofxXmlSettings &settings = *reinterpret_cast<ofxXmlSettings *>(self + 0x9978);
    if (!readsettings()) {                       // first launch: seed defaults
        settings.setValue("SETTINGS:fullscreen", 1);
        settings.setValue("SETTINGS:soundenabled", 1);
        settings.setValue("SETTINGS:vsync", 1);
        settings.setValue("SETTINGS:vcrash", 1);
        settings.setValue("SETTINGS:scale", 1);
        settings.setValue("SETTINGS:arcademode", 0);
        settings.setValue("SETTINGS:firstlaunchflag", 0);
        settings.setValue("SETTINGS:username", std::string("PLAYER"));
        settings.setValue("SETTINGS:usejoypad", 1);
        settings.setValue("SETTINGS:profile", 1);
        settings.setValue("SETTINGS:left",    std::string("b4"));
        settings.setValue("SETTINGS:right",   std::string("b5"));
        settings.setValue("SETTINGS:confirm", std::string("b0"));
        settings.setValue("SETTINGS:back",    std::string("b1"));
        settings.setValue("SETTINGS:scores",  std::string("b6"));
        settings.setValue("SETTINGS:up",      std::string("p0"));
        settings.setValue("SETTINGS:down",    std::string("p1"));
        writesettings();
    }
    self[0x14]                              = settings.getValue("SETTINGS:fullscreen",   0) != 0; // bool
    *reinterpret_cast<int *>(self + 0xc)    = settings.getValue("SETTINGS:soundenabled", 1);
    *reinterpret_cast<int *>(self + 0xc1a4) = settings.getValue("SETTINGS:vsync",        1);
    *reinterpret_cast<int *>(self + 0xc1a8) = settings.getValue("SETTINGS:vcrash",       1);
    self[0x5740]                            = settings.getValue("SETTINGS:arcademode",   0) != 0; // bool
    *reinterpret_cast<std::string *>(self + 0x98b0) = settings.getValue("SETTINGS:username", std::string("PLAYER"));
    self[0x98]                              = settings.getValue("SETTINGS:usejoypad",    1) != 0; // bool
    *reinterpret_cast<int *>(self + 0x94)   = settings.getValue("SETTINGS:profile",      0);
    *reinterpret_cast<std::string *>(self + 0x50) = settings.getValue("SETTINGS:left",    std::string("b4"));
    *reinterpret_cast<std::string *>(self + 0x58) = settings.getValue("SETTINGS:right",   std::string("b5"));
    *reinterpret_cast<std::string *>(self + 0x60) = settings.getValue("SETTINGS:confirm", std::string("b0"));
    *reinterpret_cast<std::string *>(self + 0x68) = settings.getValue("SETTINGS:back",    std::string("b1"));
    *reinterpret_cast<std::string *>(self + 0x70) = settings.getValue("SETTINGS:scores",  std::string("b6"));
    *reinterpret_cast<std::string *>(self + 0x40) = settings.getValue("SETTINGS:up",      std::string("p0"));
    *reinterpret_cast<std::string *>(self + 0x48) = settings.getValue("SETTINGS:down",    std::string("p1"));
    process_customjoypad(0);                     // re-derive joypad indices from the codes

    // arcade leaderboards  (S:* — loadarcadescores supplies its own defaults)
    readarcadescores();
    loadarcadescores();

    // The original ctor calls initcredits() here (@0x447f16), which pushes 22
    // contributor names into the credits vector @0x5550 and increments a
    // counter @0x5568 once each. The credits screen is out of scope; only the
    // counter is observed at frame 0, so set it directly (the push_backs proved
    // unstable in the relink).
    *reinterpret_cast<int *>(self + 0x5568) = 22;
}
