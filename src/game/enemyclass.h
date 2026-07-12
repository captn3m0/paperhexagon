// Reconstructed declaration of Super Hexagon's `enemyclass` (a single obstacle).
// Layout from the constructor/clear stores at offsets 0x0..0x10.
#ifndef PLAYAGON_ENEMYCLASS_H
#define PLAYAGON_ENEMYCLASS_H

class enemyclass {
public:
    int  field0;        // 0x0
    int  distance;      // 0x4  (init 0xa0)
    int  width;         // 0x8  (init 0xf)
    int  fieldc;        // 0xc
    char active;        // 0x10

    enemyclass();
    void clear();
};

#endif  // PLAYAGON_ENEMYCLASS_H
