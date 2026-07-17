// Playdate drop-in for ofxXmlSettings: a flat "TAG:sub" -> value store,
// persisted as key=value lines through pd->file (the app's Data directory).
// The game only uses colon-joined leaf paths for settings/scores, so no XML
// tree is needed. The pushTag/getAttribute group exists only for scoreclass's
// leaderboard-response parsing, which can never run here (no HTTP) — stubs.
#ifndef PLAYAGON_PD_OFXXMLSETTINGS_H
#define PLAYAGON_PD_OFXXMLSETTINGS_H

#include <string>
#include <map>

class ofxXmlSettings {
public:
    std::map<std::string, std::string> kv;

    bool loadFile(const std::string &path);    // pdof.cpp (pd->file)
    bool saveFile(const std::string &path);    // pdof.cpp (pd->file)
    bool loadFromBuffer(const std::string &) { return false; }

    int getValue(const std::string &key, int def) {
        std::map<std::string, std::string>::iterator it = kv.find(key);
        return it == kv.end() ? def : atoi(it->second.c_str());
    }
    double getValue(const std::string &key, double def) {
        std::map<std::string, std::string>::iterator it = kv.find(key);
        return it == kv.end() ? def : atof(it->second.c_str());
    }
    std::string getValue(const std::string &key, const std::string &def) {
        std::map<std::string, std::string>::iterator it = kv.find(key);
        return it == kv.end() ? def : it->second;
    }
    std::string getValue(const std::string &key, const char *def) {
        return getValue(key, std::string(def));
    }

    void setValue(const std::string &key, int v) {
        char buf[32];
        snprintf(buf, sizeof buf, "%d", v);
        kv[key] = buf;
    }
    void setValue(const std::string &key, double v) {
        char buf[48];
        snprintf(buf, sizeof buf, "%.17g", v);
        kv[key] = buf;
    }
    void setValue(const std::string &key, const std::string &v) { kv[key] = v; }
    void setValue(const std::string &key, const char *v) { kv[key] = v; }

    // leaderboard-response parsing only (unreachable on this build)
    bool pushTag(const std::string &) { return false; }
    void popTag() {}
    int  getNumTags(const std::string &) { return 0; }
    std::string getAttribute(const std::string &, const std::string &,
                             const std::string &def, int = 0) { return def; }
    int getAttribute(const std::string &, const std::string &, int def, int = 0) { return def; }
};

#endif
