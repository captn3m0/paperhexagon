// Super Hexagon `helpclass` — matched method implementations.
//
// Verify with:  tools/match.py build src/game/helpclass.cpp --update
#include "helpclass.h"
#include "ofMain.h"   // ofToString
#include <cmath>
#include <iostream>   // the original TU pulls in <iostream>; emits the ios_base::Init static ctor

// build the per-degree lookup tables: sintable[k] = sin(k deg), costable[k] =
// cos(k deg), for k = 0..359 (the loop counter i steps by 2, angle = i*pi/360).
void helpclass::init() {
    double s = 0.0, c = 1.0;                 // angle 0: sin=0, cos=1
    for (int i = 0; ; i += 2) {
        sintable.push_back(s);
        costable.push_back(c);
        if (i == 0x2ce)
            break;
        // orig 0x457ea6: mul by pi THEN divide by 360 (folding (pi/360) into
        // one constant changes the product by 1 ULP -> whole-table drift; the
        // hybrid2 cert caught it at frame 3). dockcc contracts the sin+cos
        // pair into the same sincos call orig uses.
        double a = (double)(i + 2) * 3.141592653589793 / 360.0;
        s = std::sin(a);
        c = std::cos(a);
    }
    glow = 0;
    glow_dir = 0;
    glow_counter = 0;
}

// wrap (v + 32) into [0, 63]  (signed modulo by 64)
int helpclass::opa(int v) {
    return (v + 32) % 64;
}

bool helpclass::inbox(int x, int y, int x0, int y0, int x1, int y1) {
    if (x > x1) return false;
    if (x < x0) return false;
    return y <= y1 && y >= y0;
}

bool helpclass::inboxw(int x, int y, int x0, int y0, int w, int h) {
    if (x < x0) return false;
    if (x > x0 + w) return false;
    if (y < y0) return false;
    return y <= y0 + h;
}

int helpclass::opdir(int d) {
    if (d == 0) return 1;
    if (d == 1) return 0;
    if (d == 2) return 3;
    return (d == 3) ? 2 : 0;   // GCC: xor/cmp/sete/add — matches the original
}

// zero-pad n to at least two digits
std::string helpclass::twodigits(int n) {
    if (n < 10)
        return "0" + ofToString(n);
    return ofToString(n);
}

// zero-pad n to at least three digits
std::string helpclass::threedigits(int n) {
    if (n < 10)
        return "00" + ofToString(n);
    if (n < 100)
        return "0" + ofToString(n);
    return ofToString(n);
}

// spell out small numbers (used by the level/rank UI)
std::string helpclass::number(int n) {
    switch (n) {
    case 0:  return "Zero";
    case 1:  return "One";
    case 2:  return "Two";
    case 3:  return "Three";
    case 4:  return "Four";
    case 5:  return "Five";
    case 6:  return "Six";
    case 7:  return "Seven";
    case 8:  return "Eight";
    case 9:  return "Nine";
    case 10: return "Ten";
    case 11: return "Eleven";
    case 12: return "Twelve";
    case 13: return "Thirteen";
    case 14: return "Fourteen";
    case 15: return "Fifteen";
    case 16: return "Sixteen";
    case 17: return "Seventeen";
    case 18: return "Eighteen";
    case 19: return "Nineteen";
    case 20: return "Twenty";
    case 21: return "Twenty One";
    default: return "Some";
    }
}

// format a dollar amount with thousands separators, e.g. 1234567 -> "$1,234,567"
std::string helpclass::thousand(int n) {
    if (n < 1000)
        return "$" + ofToString(n);
    if (n < 1000000)
        return "$" + ofToString(n / 1000) + "," + threedigits(n % 1000);
    return "$" + ofToString(n / 1000000) + "," + threedigits((n / 1000) % 1000)
           + "," + threedigits(n % 1000);
}

// advance the "glow" pulse: counter cycles 0..63; glow ping-pongs between ~2 and ~0x3d.
void helpclass::updateglow() {
    int c = glow_counter + 1;
    if (c >= 0x40)
        c = 0;
    glow_counter = c;

    if (glow_dir == 0) {
        glow += 2;
        if (glow > 0x3d)
            glow_dir = 1;
    } else {
        glow -= 2;
        if (glow < 2)
            glow_dir = 0;
    }
}
