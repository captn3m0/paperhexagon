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

    // sniprintf (device) / snprintf (simulator): plain "%d" never needs
    // float support, but newlib's plain `snprintf` symbol is unconditionally
    // the float-capable engine regardless of the format string used at any
    // given call site — using it at all drags in dtoa (see
    // playdate/src/pd_syscalls.c). sniprintf is a newlib-only extension not
    // available against the simulator's host glibc, which has no such
    // link-size concern anyway. No setValue(double) overload here: nothing
    // in src/game/ ever calls it (checked every call site) — it used to
    // exist for desktop ofxXmlSettings API parity but was dead weight that
    // pulled in the whole dtoa/stdio chain for zero callers.
    void setValue(const std::string &key, int v) {
        char buf[32];
#ifdef TARGET_PLAYDATE
        sniprintf(buf, sizeof buf, "%d", v);
#else
        snprintf(buf, sizeof buf, "%d", v);
#endif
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
