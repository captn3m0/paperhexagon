// Reconstructed declaration of Super Hexagon's `helpclass` (small math/geometry
// helpers). These take only parameters, so no member layout is needed yet.
#ifndef PLAYAGON_HELPCLASS_H
#define PLAYAGON_HELPCLASS_H

#include <cstddef>
#include <string>
#include <vector>

class helpclass {
public:
    std::vector<double> sintable;                       // 0x00  (sin(k deg), k=0..359)
    std::vector<double> costable;                       // 0x18  (cos(k deg))
    int  glow;                                          // 0x30  (ping-pong 2..0x3d)
    int  glow_counter;                                  // 0x34  (cycles 0..63)
    int  glow_dir;                                      // 0x38  (0 up, 1 down)
    char _pad_3c[0x48 - 0x3c];                          // 0x3c  (-> object size 0x48)

    void init();
    int  opa(int v);
    int  opdir(int d);                                  // (v + 32) wrapped into 0..63
    void updateglow();
    bool inbox(int x, int y, int x0, int y0, int x1, int y1);
    bool inboxw(int x, int y, int x0, int y0, int w, int h);
    std::string twodigits(int n);
    std::string threedigits(int n);
    std::string number(int n);
    std::string thousand(int n);
};

// Layout is now compiler-natural (all access is by named member).

#endif  // PLAYAGON_HELPCLASS_H
