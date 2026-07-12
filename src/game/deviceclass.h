// Reconstructed declaration of Super Hexagon's `deviceclass`: holds the platform
// profile (keyboard vs touch UI hint strings) and the render dimensions.
#ifndef PLAYAGON_DEVICECLASS_H
#define PLAYAGON_DEVICECLASS_H

#include <string>

class deviceclass {
public:
    std::string text[20];   // 0x00  UI hint strings (only 0..11 used)
    int  devicemode;        // 0xa0  (0 = keyboard/desktop, 1 = touch)
    int  deviceparam;       // 0xa4
    int  width;             // 0xa8  (read by graphicsclass::setwindowsize)
    int  height;            // 0xac

    void init(int mode, int param);
};

#endif  // PLAYAGON_DEVICECLASS_H
