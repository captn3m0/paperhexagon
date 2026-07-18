// Super Hexagon `enemyclass` — matched method implementations.
//
// Verify with:  tools/match.py build src/game/enemyclass.cpp --update
#include "enemyclass.h"
#include <iostream>

// A fresh obstacle starts inactive, one screen out (distance 160), at the
// default wall thickness (width 15). clear() resets an existing slot to the
// same state, so both share these defaults.
enemyclass::enemyclass()
    : field0(0), distance(160), width(15), fieldc(0), active(0) {}

void enemyclass::clear() {
    field0 = 0;
    distance = 160;
    width = 15;
    fieldc = 0;
    active = 0;
}
