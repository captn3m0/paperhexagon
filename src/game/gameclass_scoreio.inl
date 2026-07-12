// Score/settings persistence. Each builds "<userdir>/<name>.dat" and loads or
// saves the corresponding ofxXmlSettings member (xml98f0 = scores, reused for
// both the game and arcade files; xml9978 = settings).
static std::string userpath(const char *name) {
    char buf[4096];
    getUserDir(buf);
    std::strcat(buf, name);
    return std::string(buf);
}

int gameclass::readgamescores() {
    return xml98f0.loadFile(userpath("/suphex.dat"));
}

void gameclass::writegamescores() {
    xml98f0.saveFile(userpath("/suphex.dat"));
}

int gameclass::readarcadescores() {
    return xml98f0.loadFile(userpath("/scores.dat"));
}

void gameclass::writearcadescores() {
    xml98f0.saveFile(userpath("/scores.dat"));
}

int gameclass::readsettings() {
    return xml9978.loadFile(userpath("/settings.dat"));
}

void gameclass::writesettings() {
    xml9978.saveFile(userpath("/settings.dat"));
}
