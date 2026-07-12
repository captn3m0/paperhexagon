// Score/settings persistence. Each builds "<userdir>/<name>.dat" and loads or
// saves the corresponding ofxXmlSettings member (scores @0x98f0 reused for both
// game and arcade files; settings @0x9978).
#define SCORES_XML(self)   (*reinterpret_cast<ofxXmlSettings *>((self) + 0x98f0))
#define SETTINGS_XML(self) (*reinterpret_cast<ofxXmlSettings *>((self) + 0x9978))

static std::string userpath(const char *name) {
    char buf[4096];
    getUserDir(buf);
    std::strcat(buf, name);
    return std::string(buf);
}

int gameclass::readgamescores() {
    return SCORES_XML(reinterpret_cast<char *>(this)).loadFile(userpath("/suphex.dat"));
}

void gameclass::writegamescores() {
    SCORES_XML(reinterpret_cast<char *>(this)).saveFile(userpath("/suphex.dat"));
}

int gameclass::readarcadescores() {
    return SCORES_XML(reinterpret_cast<char *>(this)).loadFile(userpath("/scores.dat"));
}

void gameclass::writearcadescores() {
    SCORES_XML(reinterpret_cast<char *>(this)).saveFile(userpath("/scores.dat"));
}

int gameclass::readsettings() {
    return SETTINGS_XML(reinterpret_cast<char *>(this)).loadFile(userpath("/settings.dat"));
}

void gameclass::writesettings() {
    SETTINGS_XML(reinterpret_cast<char *>(this)).saveFile(userpath("/settings.dat"));
}
