// Score persistence: long ofxXmlSettings getValue/setValue sequences,
// recovered as (tag, field) pairs by tools/xmlgen.py.

#define XML_(self) (*reinterpret_cast<ofxXmlSettings *>((self) + 0x98f0))

void gameclass::loadgamescores() {
    char *self = reinterpret_cast<char *>(this);
    *reinterpret_cast<int *>(self + 0x28a0) = XML_(self).getValue("VARIABLES:besttime0", 0);
    *reinterpret_cast<int *>(self + 0x28a4) = XML_(self).getValue("VARIABLES:besttime1", 0);
    *reinterpret_cast<int *>(self + 0x28a8) = XML_(self).getValue("VARIABLES:besttime2", 0);
    *reinterpret_cast<int *>(self + 0x28ac) = XML_(self).getValue("VARIABLES:besttime3", 0);
    *reinterpret_cast<int *>(self + 0x28b0) = XML_(self).getValue("VARIABLES:besttime4", 0);
    *reinterpret_cast<int *>(self + 0x28b4) = XML_(self).getValue("VARIABLES:besttime5", 0);
    *reinterpret_cast<int *>(self + 0x53c8) = XML_(self).getValue("VARIABLES:unlockedhyper0", 0);
    *reinterpret_cast<int *>(self + 0x53cc) = XML_(self).getValue("VARIABLES:unlockedhyper1", 0);
    *reinterpret_cast<int *>(self + 0x53d0) = XML_(self).getValue("VARIABLES:unlockedhyper2", 0);
    *reinterpret_cast<int *>(self + 0x53e0) = XML_(self).getValue("VARIABLES:finishedhyper0", 0);
    *reinterpret_cast<int *>(self + 0x53e4) = XML_(self).getValue("VARIABLES:finishedhyper1", 0);
    *reinterpret_cast<int *>(self + 0x53e8) = XML_(self).getValue("VARIABLES:finishedhyper2", 0);
    *reinterpret_cast<int *>(self + 0x5518) = XML_(self).getValue("VARIABLES:tutorialflag", 0);
}

// Wipe the current record. In normal mode just save the cleared scores; in
// arcade mode also rebuild the six leaderboards to their default entries and
// snapshot the (now-zero) best times into the arcade record.
void gameclass::clearscore() {
    char *self = reinterpret_cast<char *>(this);
    for (int i = 0; i < 6; i++)
        *reinterpret_cast<int *>(self + 0x28a0 + i * 4) = 0;   // besttimes
    *reinterpret_cast<int *>(self + 0x28b8) = 0;               // current_time
    *reinterpret_cast<int *>(self + 0x28d4) = 0;               // cur_stage_num
    *reinterpret_cast<int *>(self + 0x53c8) = 0;
    *reinterpret_cast<int *>(self + 0x53cc) = 0;
    *reinterpret_cast<int *>(self + 0x53d0) = 0;
    *reinterpret_cast<int *>(self + 0x53e0) = 0;
    *reinterpret_cast<int *>(self + 0x53e4) = 0;
    *reinterpret_cast<int *>(self + 0x53e8) = 0;

    if (self[0x5740] == 0) {                                   // normal mode
        savescore();
        savearcadescores();
        return;
    }
    self[0x5740] = 0;                                          // arcade mode
    savescore();
    self[0x5740] = 1;

    static const char *const names[5] = {"HEXAGON", "PENTAGON", "SQUARE", "TRIANGLE", "LINE"};
    static const int times[5] = {3600, 2700, 1800, 1200, 600};
    for (int k = 0; k < 6; k++)
        for (int j = 0; j < 5; j++) {
            *reinterpret_cast<std::string *>(self + (long)(k * 5 + j) * 8 + 0x55c0) = names[j];
            *reinterpret_cast<int *>(self + (long)k * 0x14 + 0x56b0 + j * 4) = times[j];
        }

    *reinterpret_cast<int *>(self + 0x53c8) = 1;
    *reinterpret_cast<int *>(self + 0x53cc) = 1;
    *reinterpret_cast<int *>(self + 0x53d0) = 1;
    *reinterpret_cast<int *>(self + 0x53e0) = 1;
    *reinterpret_cast<int *>(self + 0x53e4) = 1;
    *reinterpret_cast<int *>(self + 0x53e8) = 1;
    for (int i = 0; i < 6; i++) {
        *reinterpret_cast<int *>(self + 0x5728 + i * 4) = *reinterpret_cast<int *>(self + 0x28a0 + i * 4);
        *reinterpret_cast<int *>(self + 0x28a0 + i * 4) = 0;
    }
    *reinterpret_cast<int *>(self + 0x5518) = 1;
    savearcadescores();
}

// Load the six arcade leaderboards from the arcade XML (0x9a00), defaulting each
// entry to the built-in stage name / threshold time, plus the six best times.
void gameclass::loadarcadescores() {
    char *self = reinterpret_cast<char *>(this);
    ofxXmlSettings &xml = *reinterpret_cast<ofxXmlSettings *>(self + 0x9a00);
    static const char *const dname[5] = {"HEXAGON", "PENTAGON", "SQUARE", "TRIANGLE", "LINE"};
    static const int dtime[5] = {3600, 2700, 1800, 1200, 600};
    for (int k = 0; k < 6; k++) {
        for (int j = 0; j < 5; j++) {
            int i = k * 5 + j;
            *reinterpret_cast<std::string *>(self + (long)i * 8 + 0x55c0) =
                xml.getValue("S:n" + ofToString(i), std::string(dname[j]));
        }
        for (int j = 0; j < 5; j++) {
            int i = k * 5 + j;
            *reinterpret_cast<int *>(self + (long)k * 0x14 + 0x56b0 + j * 4) =
                xml.getValue("S:s" + ofToString(i), dtime[j]);
        }
    }
    for (int i = 0; i < 6; i++)
        *reinterpret_cast<int *>(self + 0x5728 + i * 4) = xml.getValue("S:b" + ofToString(i), 0);
}

// Persist the six arcade leaderboards to the arcade XML (0x9a00): each of the 30
// entries as a name ("S:n<i>") + score ("S:s<i>"), plus the six arcade best
// times ("S:b<i>"), then write the file.
void gameclass::savearcadescores() {
    char *self = reinterpret_cast<char *>(this);
    ofxXmlSettings &xml = *reinterpret_cast<ofxXmlSettings *>(self + 0x9a00);
    for (int k = 0; k < 6; k++) {
        for (int j = 0; j < 5; j++) {
            int i = k * 5 + j;
            xml.setValue("S:n" + ofToString(i),
                         *reinterpret_cast<std::string *>(self + (long)i * 8 + 0x55c0));
        }
        for (int j = 0; j < 5; j++) {
            int i = k * 5 + j;
            xml.setValue("S:s" + ofToString(i),
                         *reinterpret_cast<int *>(self + (long)k * 0x14 + 0x56b0 + j * 4));
        }
    }
    for (int i = 0; i < 6; i++)
        xml.setValue("S:b" + ofToString(i), *reinterpret_cast<int *>(self + 0x5728 + i * 4));
    writearcadescores();
}

void gameclass::savesettings() {
    char *self = reinterpret_cast<char *>(this);
    ofxXmlSettings &xml = *reinterpret_cast<ofxXmlSettings *>(self + 0x9978);
    xml.setValue("SETTINGS:fullscreen",   self[0x14] != 0 ? 1 : 0);
    xml.setValue("SETTINGS:soundenabled", *reinterpret_cast<int *>(self + 0xc));
    xml.setValue("SETTINGS:vsync",        *reinterpret_cast<int *>(self + 0xc1a4));
    xml.setValue("SETTINGS:vcrash",       *reinterpret_cast<int *>(self + 0xc1a8));
    xml.setValue("SETTINGS:arcademode",   self[0x5740] != 0 ? 1 : 0);
    xml.setValue("SETTINGS:username",  *reinterpret_cast<std::string *>(self + 0x98b0));
    xml.setValue("SETTINGS:usejoypad",    self[0x98] != 0 ? 1 : 0);
    xml.setValue("SETTINGS:profile",      *reinterpret_cast<int *>(self + 0x94));
    xml.setValue("SETTINGS:left",    *reinterpret_cast<std::string *>(self + 0x50));
    xml.setValue("SETTINGS:right",   *reinterpret_cast<std::string *>(self + 0x58));
    xml.setValue("SETTINGS:confirm", *reinterpret_cast<std::string *>(self + 0x60));
    xml.setValue("SETTINGS:back",    *reinterpret_cast<std::string *>(self + 0x68));
    xml.setValue("SETTINGS:scores",  *reinterpret_cast<std::string *>(self + 0x70));
    xml.setValue("SETTINGS:up",      *reinterpret_cast<std::string *>(self + 0x40));
    xml.setValue("SETTINGS:down",    *reinterpret_cast<std::string *>(self + 0x48));
    writesettings();
}

void gameclass::savescore() {
    char *self = reinterpret_cast<char *>(this);
    if (self[0x5740] == 0) {          // normal mode: persist the game scores
    XML_(self).setValue("VARIABLES:besttime0", *reinterpret_cast<int *>(self + 0x28a0));
    XML_(self).setValue("VARIABLES:besttime1", *reinterpret_cast<int *>(self + 0x28a4));
    XML_(self).setValue("VARIABLES:besttime2", *reinterpret_cast<int *>(self + 0x28a8));
    XML_(self).setValue("VARIABLES:besttime3", *reinterpret_cast<int *>(self + 0x28ac));
    XML_(self).setValue("VARIABLES:besttime4", *reinterpret_cast<int *>(self + 0x28b0));
    XML_(self).setValue("VARIABLES:besttime5", *reinterpret_cast<int *>(self + 0x28b4));
    XML_(self).setValue("VARIABLES:unlockedhyper0", *reinterpret_cast<int *>(self + 0x53c8));
    XML_(self).setValue("VARIABLES:unlockedhyper1", *reinterpret_cast<int *>(self + 0x53cc));
    XML_(self).setValue("VARIABLES:unlockedhyper2", *reinterpret_cast<int *>(self + 0x53d0));
    XML_(self).setValue("VARIABLES:finishedhyper0", *reinterpret_cast<int *>(self + 0x53e0));
    XML_(self).setValue("VARIABLES:finishedhyper1", *reinterpret_cast<int *>(self + 0x53e4));
    XML_(self).setValue("VARIABLES:finishedhyper2", *reinterpret_cast<int *>(self + 0x53e8));
    XML_(self).setValue("VARIABLES:tutorialflag", *reinterpret_cast<int *>(self + 0x5518));
        writegamescores();
        return;
    }
    savearcadescores();               // arcade mode
}
