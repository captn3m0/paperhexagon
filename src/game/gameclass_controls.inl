// Bind a control key: store the key name into the matching std::string member
// (up 0x40, down 0x48, left 0x50, right 0x58, confirm 0x60, back 0x68,
// scores 0x70), mark it assigned, and re-derive the joypad mapping.
void gameclass::assigncontrol(int which, std::string val) {
    switch (which) {
    case 2: controlnames[2] = val; assigned[2] = 1; break;   // left  @0x50 / 0x27
    case 3: controlnames[3] = val; assigned[3] = 1; break;   // right @0x58 / 0x28
    case 4: controlnames[4] = val; assigned[4] = 1; break;   // confirm
    case 5: controlnames[5] = val; assigned[6] = 1; break;   // back  @0x68 / 0x2b
    case 6: controlnames[6] = val; assigned[7] = 1; break;   // scores @0x70 / 0x2c
    case 7: controlnames[0] = val; assigned[0] = 1; break;   // up    @0x40 / 0x25
    case 8: controlnames[1] = val; assigned[1] = 1; break;   // down  @0x48 / 0x26
    }
    process_customjoypad(0);
}

// Re-derive the numeric joypad button/axis indices from the stored control
// codes (the digits after the kind prefix) into the parsed-index fields.
static int parsejoy(const std::string &code) {
    return ofToInt(code.size() > 1 ? code.substr(1) : std::string());
}
void gameclass::process_customjoypad(int mode) {
    if (mode != 0)
        return;
    joyidx[2] = parsejoy(controlnames[2]);   // left
    joyidx[3] = parsejoy(controlnames[3]);   // right
    joyidx[0] = parsejoy(controlnames[0]);   // up
    joyidx[1] = parsejoy(controlnames[1]);   // down
    joyidx[4] = parsejoy(controlnames[4]);   // confirm
    joyidx[5] = parsejoy(controlnames[5]);   // back
    joyidx[6] = parsejoy(controlnames[6]);   // scores
}

// Turn a stored control code ("<kind><index>") into a display name: b=button,
// p=d-pad, +/- = joystick axis direction.
std::string gameclass::getcontrolname(std::string code) {
    std::string num = code.substr(1);
    switch (code[0]) {
    case 'b': return "BUTTON " + num;
    case 'p': return "D-PAD " + num;
    case '+': return "AXIS " + num + " +";
    case '-': return "AXIS " + num + " -";
    default:  return "???";
    }
}
