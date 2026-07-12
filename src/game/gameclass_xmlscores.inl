// Score persistence: long ofxXmlSettings getValue/setValue sequences,
// recovered as (tag, field) pairs by tools/xmlgen.py. xml98f0 = game/arcade
// scores, xml9978 = settings, xml9a00 = arcade leaderboards.

void gameclass::loadgamescores() {
    besttimes[0] = xml98f0.getValue("VARIABLES:besttime0", 0);
    besttimes[1] = xml98f0.getValue("VARIABLES:besttime1", 0);
    besttimes[2] = xml98f0.getValue("VARIABLES:besttime2", 0);
    besttimes[3] = xml98f0.getValue("VARIABLES:besttime3", 0);
    besttimes[4] = xml98f0.getValue("VARIABLES:besttime4", 0);
    besttimes[5] = xml98f0.getValue("VARIABLES:besttime5", 0);
    compl_a[0] = xml98f0.getValue("VARIABLES:unlockedhyper0", 0);
    compl_a[1] = xml98f0.getValue("VARIABLES:unlockedhyper1", 0);
    compl_a[2] = xml98f0.getValue("VARIABLES:unlockedhyper2", 0);
    compl_b[0] = xml98f0.getValue("VARIABLES:finishedhyper0", 0);
    compl_b[1] = xml98f0.getValue("VARIABLES:finishedhyper1", 0);
    compl_b[2] = xml98f0.getValue("VARIABLES:finishedhyper2", 0);
    tutorialflag = xml98f0.getValue("VARIABLES:tutorialflag", 0);
}

// Wipe the current record. In normal mode just save the cleared scores; in
// arcade mode also rebuild the six leaderboards to their default entries and
// snapshot the (now-zero) best times into the arcade record.
void gameclass::clearscore() {
    for (int i = 0; i < 6; i++)
        besttimes[i] = 0;
    current_time = 0;
    cur_stage_num = 0;
    compl_a[0] = 0;
    compl_a[1] = 0;
    compl_a[2] = 0;
    compl_b[0] = 0;
    compl_b[1] = 0;
    compl_b[2] = 0;

    if (arcademode == 0) {                                     // normal mode
        savescore();
        savearcadescores();
        return;
    }
    arcademode = 0;                                            // arcade mode
    savescore();
    arcademode = 1;

    static const char *const names[5] = {"HEXAGON", "PENTAGON", "SQUARE", "TRIANGLE", "LINE"};
    static const int times[5] = {3600, 2700, 1800, 1200, 600};
    for (int k = 0; k < 6; k++)
        for (int j = 0; j < 5; j++) {
            arcadenames[k * 5 + j] = names[j];
            arcadetimes[k][j] = times[j];
        }

    compl_a[0] = 1;
    compl_a[1] = 1;
    compl_a[2] = 1;
    compl_b[0] = 1;
    compl_b[1] = 1;
    compl_b[2] = 1;
    for (int i = 0; i < 6; i++) {
        arcade_besttimes[i] = besttimes[i];
        besttimes[i] = 0;
    }
    tutorialflag = 1;
    savearcadescores();
}

// Load the six arcade leaderboards from the arcade XML, defaulting each entry to
// the built-in stage name / threshold time, plus the six best times.
void gameclass::loadarcadescores() {
    static const char *const dname[5] = {"HEXAGON", "PENTAGON", "SQUARE", "TRIANGLE", "LINE"};
    static const int dtime[5] = {3600, 2700, 1800, 1200, 600};
    for (int k = 0; k < 6; k++) {
        for (int j = 0; j < 5; j++) {
            int i = k * 5 + j;
            arcadenames[i] = xml9a00.getValue("S:n" + ofToString(i), std::string(dname[j]));
        }
        for (int j = 0; j < 5; j++) {
            int i = k * 5 + j;
            arcadetimes[k][j] = xml9a00.getValue("S:s" + ofToString(i), dtime[j]);
        }
    }
    for (int i = 0; i < 6; i++)
        arcade_besttimes[i] = xml9a00.getValue("S:b" + ofToString(i), 0);
}

// Persist the six arcade leaderboards to the arcade XML: each of the 30 entries
// as a name ("S:n<i>") + score ("S:s<i>"), plus the six arcade best times
// ("S:b<i>"), then write the file.
void gameclass::savearcadescores() {
    for (int k = 0; k < 6; k++) {
        for (int j = 0; j < 5; j++) {
            int i = k * 5 + j;
            xml9a00.setValue("S:n" + ofToString(i), arcadenames[i]);
        }
        for (int j = 0; j < 5; j++) {
            int i = k * 5 + j;
            xml9a00.setValue("S:s" + ofToString(i), arcadetimes[k][j]);
        }
    }
    for (int i = 0; i < 6; i++)
        xml9a00.setValue("S:b" + ofToString(i), arcade_besttimes[i]);
    writearcadescores();
}

void gameclass::savesettings() {
    xml9978.setValue("SETTINGS:fullscreen",   fullscreen != 0 ? 1 : 0);
    xml9978.setValue("SETTINGS:soundenabled", soundenabled);
    xml9978.setValue("SETTINGS:vsync",        field_c1a4);
    xml9978.setValue("SETTINGS:vcrash",       field_c1a8);
    xml9978.setValue("SETTINGS:arcademode",   arcademode != 0 ? 1 : 0);
    xml9978.setValue("SETTINGS:username",     sc.username);
    xml9978.setValue("SETTINGS:usejoypad",    usejoypad != 0 ? 1 : 0);
    xml9978.setValue("SETTINGS:profile",      profile);
    xml9978.setValue("SETTINGS:left",    controlnames[2]);
    xml9978.setValue("SETTINGS:right",   controlnames[3]);
    xml9978.setValue("SETTINGS:confirm", controlnames[4]);
    xml9978.setValue("SETTINGS:back",    controlnames[5]);
    xml9978.setValue("SETTINGS:scores",  controlnames[6]);
    xml9978.setValue("SETTINGS:up",      controlnames[0]);
    xml9978.setValue("SETTINGS:down",    controlnames[1]);
    writesettings();
}

void gameclass::savescore() {
    if (arcademode == 0) {            // normal mode: persist the game scores
        xml98f0.setValue("VARIABLES:besttime0", besttimes[0]);
        xml98f0.setValue("VARIABLES:besttime1", besttimes[1]);
        xml98f0.setValue("VARIABLES:besttime2", besttimes[2]);
        xml98f0.setValue("VARIABLES:besttime3", besttimes[3]);
        xml98f0.setValue("VARIABLES:besttime4", besttimes[4]);
        xml98f0.setValue("VARIABLES:besttime5", besttimes[5]);
        xml98f0.setValue("VARIABLES:unlockedhyper0", compl_a[0]);
        xml98f0.setValue("VARIABLES:unlockedhyper1", compl_a[1]);
        xml98f0.setValue("VARIABLES:unlockedhyper2", compl_a[2]);
        xml98f0.setValue("VARIABLES:finishedhyper0", compl_b[0]);
        xml98f0.setValue("VARIABLES:finishedhyper1", compl_b[1]);
        xml98f0.setValue("VARIABLES:finishedhyper2", compl_b[2]);
        xml98f0.setValue("VARIABLES:tutorialflag", tutorialflag);
        writegamescores();
        return;
    }
    savearcadescores();               // arcade mode
}
