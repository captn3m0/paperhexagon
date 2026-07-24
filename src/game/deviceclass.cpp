// Paper Hexagon `deviceclass` — accurate (non-byte-exact) implementation.
//
// Verify with:  tools/match.py build src/game/deviceclass.cpp --update
#include "deviceclass.h"
#include <iostream>

// Load the platform UI-hint strings: mode 0 = keyboard/desktop, mode 1 = touch.
void deviceclass::init(int mode, int param) {
    for (int i = 0; i < 20; i++)
        text[i] = "";
    if (mode == 0) {
        text[0]  = "ESC - RETURN TO MENU";
        text[1]  = "PRESS SPACE TO START";
        text[2]  = "ESC - STAGE SELECT";
        text[3]  = "PRESS LEFT AND RIGHT KEYS";
        text[4]  = "TO MOVE AROUND THE HEXAGON";
        text[5]  = "PRESS SPACE TO CONTINUE";
        text[6]  = "PRESS SPACE TO RETRY";
        text[7]  = "ESC - QUIT";
        text[8]  = "ESC - CANCEL";
        text[9]  = "PRESS SPACE TO CONFIRM";
        text[10] = "C - CLEAR RECORDS";
        text[11] = "TAB - HIGH SCORES";
        devicemode = 0;
        deviceparam = 0;
    } else if (mode == 1) {
        text[0]  = "MAIN MENU";
        text[1]  = "TAP TO START";
        text[2]  = "STAGE SELECT";
        text[3]  = "TOUCH THE LEFT AND RIGHT";
        text[4]  = "SIDES OF THE SCREEN TO MOVE";
        text[5]  = "TAP TO CONTINUE";
        text[6]  = "TAP THE SCREEN TO RETRY";
        text[7]  = "CREDITS";
        text[8]  = "CANCEL";
        text[9]  = "TAP TO CONFIRM";
        text[10] = "CLEAR RECORDS";
        text[11] = "HIGH SCORES";
        devicemode = 1;
        deviceparam = param;
    }
}
