// Bind a control key: store the key name into the matching std::string member
// (up 0x40, down 0x48, left 0x50, right 0x58, confirm 0x60, back 0x68,
// scores 0x70), mark it assigned, and re-derive the joypad mapping.
void gameclass::assigncontrol(int which, std::string val) {
    char *self = reinterpret_cast<char *>(this);
    switch (which) {
    case 2: *reinterpret_cast<std::string *>(self + 0x50) = val; self[0x27] = 1; break;
    case 3: *reinterpret_cast<std::string *>(self + 0x58) = val; self[0x28] = 1; break;
    case 4: *reinterpret_cast<std::string *>(self + 0x60) = val; self[0x29] = 1; break;
    case 5: *reinterpret_cast<std::string *>(self + 0x68) = val; self[0x2b] = 1; break;
    case 6: *reinterpret_cast<std::string *>(self + 0x70) = val; self[0x2c] = 1; break;
    case 7: *reinterpret_cast<std::string *>(self + 0x40) = val; self[0x25] = 1; break;
    case 8: *reinterpret_cast<std::string *>(self + 0x48) = val; self[0x26] = 1; break;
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
    char *self = reinterpret_cast<char *>(this);
    *reinterpret_cast<int *>(self + 0x80) = parsejoy(*reinterpret_cast<std::string *>(self + 0x50)); // left
    *reinterpret_cast<int *>(self + 0x84) = parsejoy(*reinterpret_cast<std::string *>(self + 0x58)); // right
    *reinterpret_cast<int *>(self + 0x78) = parsejoy(*reinterpret_cast<std::string *>(self + 0x40)); // up
    *reinterpret_cast<int *>(self + 0x7c) = parsejoy(*reinterpret_cast<std::string *>(self + 0x48)); // down
    *reinterpret_cast<int *>(self + 0x88) = parsejoy(*reinterpret_cast<std::string *>(self + 0x60)); // confirm
    *reinterpret_cast<int *>(self + 0x8c) = parsejoy(*reinterpret_cast<std::string *>(self + 0x68)); // back
    *reinterpret_cast<int *>(self + 0x90) = parsejoy(*reinterpret_cast<std::string *>(self + 0x70)); // scores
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
