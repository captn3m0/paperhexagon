// Super Hexagon `enemyclass` — matched method implementations.
//
// Verify with:  tools/match.py build src/game/enemyclass.cpp --update
#include "enemyclass.h"
#include <iostream>

// The constructor and clear() share the same field resets.
enemyclass::enemyclass() {
    field0 = 0;
    distance = 0xa0;
    width = 0xf;
    fieldc = 0;
    active = 0;
}

void enemyclass::clear() {
    field0 = 0;
    distance = 0xa0;
    width = 0xf;
    fieldc = 0;
    active = 0;
}
