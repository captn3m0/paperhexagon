// Reconstructed declaration of Paper Hexagon's `deviceclass`: holds the platform
// profile (keyboard vs touch UI hint strings) and the render dimensions.
#ifndef PLAYAGON_DEVICECLASS_H
#define PLAYAGON_DEVICECLASS_H

#include <string>

class deviceclass {
public:
    std::string text[20];   // UI hint strings (only 0..11 used)
    int  devicemode;        // 0 = keyboard/desktop, 1 = touch
    int  deviceparam;
    int  width;             // read by graphicsclass::setwindowsize
    int  height;

    void init(int mode, int param);
};

#endif  // PLAYAGON_DEVICECLASS_H
