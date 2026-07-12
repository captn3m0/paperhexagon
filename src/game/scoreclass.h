// Reconstructed declaration of Super Hexagon's `scoreclass`. Field offsets come
// from the disassembly; the OF/STL member sizes match the original layout (see
// NEXT.md), so these are named members — the static_asserts below prove every
// offset. scoreclass wraps the online scoreboard / achievement client; on the
// Linux (GOG) build the platform hooks are empty stubs and the whole HTTP path
// is SCOPE-CUT (the ofxHttpUtils slot is left a raw, unconstructed blob).
#ifndef PLAYAGON_SCORECLASS_H
#define PLAYAGON_SCORECLASS_H

#include <cstddef>
#include <string>
#include <vector>
#include <map>
#include "ofxXmlSettings.h"

class ofxHttpResponse;

class scoreclass {
public:
    // One leaderboard row: name + two ints, stride 0x10. Constructed with
    // "ERROR"/0/0 exactly like the original ctor's fill loops.
    struct row {
        std::string name;                 // +0x0
        int         score;                // +0x8
        int         extra;                // +0xc
        row() : name("ERROR"), score(0), extra(0) {}
    };

    char flags[4];                        // 0x0     status flags ([2]=[3]=1, [0]=[1]=0)
    row  boardA[500];                     // 0x8     local scores
    row  boardB[500];                     // 0x1f48  downloaded leaderboard
    int  reqcount;                        // 0x3e88
    int  numplayers;                      // 0x3e8c  players in the getBestScores reply
    int  myrank;                          // 0x3e90
    int  field_3e94;                      // 0x3e94
    char _pad3e98[0x3ea0 - 0x3e98];       // 0x3e98
    char flag_3ea0;                       // 0x3ea0
    char _pad3ea1[0x3ea8 - 0x3ea1];       // 0x3ea1  (align xml)
    ofxXmlSettings xml;                   // 0x3ea8  response parser
    std::string responsebody;             // 0x3f30
    int  reqmethod;                       // 0x3f38  (1 = POST)
    // ofxHttpForm laid out in place @0x3f40 (action/name strings + name/value
    // vectors + values map); the addForm() call sites cast &form_action to it.
    std::string form_action;              // 0x3f40  form action / request URL
    std::string form_name;                // 0x3f48
    std::vector<std::string> form_names;  // 0x3f50
    std::vector<std::string> form_values; // 0x3f68
    std::map<std::string, std::string> form_map;   // 0x3f80
    char flag_3fb0;                       // 0x3fb0
    char _pad3fb1[0x3fb8 - 0x3fb1];       // 0x3fb1
    int  responseready;                   // 0x3fb8  (1 once a reply arrived)
    char _pad3fbc[0x3fc0 - 0x3fbc];       // 0x3fbc  (align the http slot)
    // SCOPE-CUT: the ofxHttpUtils client. The real class is 0x208 bytes but the
    // original layout only reserves 0x190 here (overflowing into `username`
    // below), so it stays a raw, unconstructed blob — every call site into it
    // is scope-cut. See scoreclass.cpp / the gameclass ctor.
    char _httpslot[0x190];                // 0x3fc0
    std::string username;                 // 0x4150
    int  reqstate;                        // 0x4158

    scoreclass();
    void init();
    void getleaderboard(int difficulty);
    void processleaderboards();
    ~scoreclass();
    // --- platform leaderboard/achievement hooks, no-ops on this build -----
    void uploadscore(int);
    void downloadscore();
    void updatescoreapi();
    void resetAchievements();
    void opengamecenter(int);
    void showAchievements();
    void callonwake();
    void callonsleep();
    void reportScore(int, int);

    const char *getleaderboardname(int i);
    void reportAchievement(int id);
    void resetleaderboards();
    void newResponse(ofxHttpResponse &response);
};

static_assert(sizeof(scoreclass::row)            == 0x10,   "row size");
static_assert(offsetof(scoreclass, boardA)       == 0x8,    "boardA");
static_assert(offsetof(scoreclass, boardB)       == 0x1f48, "boardB");
static_assert(offsetof(scoreclass, reqcount)     == 0x3e88, "reqcount");
static_assert(offsetof(scoreclass, numplayers)   == 0x3e8c, "numplayers");
static_assert(offsetof(scoreclass, myrank)       == 0x3e90, "myrank");
static_assert(offsetof(scoreclass, field_3e94)   == 0x3e94, "field_3e94");
static_assert(offsetof(scoreclass, flag_3ea0)    == 0x3ea0, "flag_3ea0");
static_assert(offsetof(scoreclass, xml)          == 0x3ea8, "xml");
static_assert(offsetof(scoreclass, responsebody) == 0x3f30, "responsebody");
static_assert(offsetof(scoreclass, reqmethod)    == 0x3f38, "reqmethod");
static_assert(offsetof(scoreclass, form_action)  == 0x3f40, "form_action");
static_assert(offsetof(scoreclass, form_name)    == 0x3f48, "form_name");
static_assert(offsetof(scoreclass, form_names)   == 0x3f50, "form_names");
static_assert(offsetof(scoreclass, form_values)  == 0x3f68, "form_values");
static_assert(offsetof(scoreclass, form_map)     == 0x3f80, "form_map");
static_assert(offsetof(scoreclass, flag_3fb0)    == 0x3fb0, "flag_3fb0");
static_assert(offsetof(scoreclass, responseready)== 0x3fb8, "responseready");
static_assert(offsetof(scoreclass, _httpslot)    == 0x3fc0, "_httpslot");
static_assert(offsetof(scoreclass, username)     == 0x4150, "username");
static_assert(offsetof(scoreclass, reqstate)     == 0x4158, "reqstate");
static_assert(sizeof(scoreclass) == 0x4160, "scoreclass size");

#endif  // PLAYAGON_SCORECLASS_H
