// Reconstructed declaration of Super Hexagon's `scoreclass`. Field offsets come
// from the disassembly; the OF/STL member sizes match the original layout (see
// NEXT.md), so these are named members. scoreclass wrapped the online scoreboard
// / achievement client, but the networking has been removed: the platform hooks
// are empty stubs and the former HTTP scaffolding (`_httpslot`, the request form
// vectors, the response body/state) survives only as inert local data the
// leaderboard UI still reads.
#ifndef PLAYAGON_SCORECLASS_H
#define PLAYAGON_SCORECLASS_H

#include <cstddef>
#include <string>
#include <vector>
#include <map>
#include "ofxXmlSettings.h"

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
    std::string responsebody;             // 0x3f30  (inert; former HTTP reply body)
    int  reqmethod;                       // 0x3f38  (inert; former 1 = POST)
    // Former request-form region @0x3f40 (action/name strings + name/value
    // vectors + values map). The HTTP request path is gone; these survive only
    // as data at their fixed offsets.
    std::string form_action;              // 0x3f40  form action / request URL
    std::string form_name;                // 0x3f48
    std::vector<std::string> form_names;  // 0x3f50
    std::vector<std::string> form_values; // 0x3f68
    std::map<std::string, std::string> form_map;   // 0x3f80
    char flag_3fb0;                       // 0x3fb0
    char _pad3fb1[0x3fb8 - 0x3fb1];       // 0x3fb1
    int  responseready;                   // 0x3fb8  (1 once a reply arrived)
    char _pad3fbc[0x3fc0 - 0x3fbc];       // 0x3fbc  (align the http slot)
    // Former ofxHttpUtils client slot. The networking is removed, so this is now
    // just reserved layout — an unconstructed 0x190-byte blob (the real client
    // was 0x208 and would have overflowed into `username` below).
    char _httpslot[0x190];                // 0x3fc0
    std::string username;                 // 0x4150
    int  reqstate;                        // 0x4158

    scoreclass();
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

    const char *getleaderboardname(int i);
    void reportAchievement(int id);
    void resetleaderboards();
};

// Layout is now compiler-natural (all access is by named member).

#endif  // PLAYAGON_SCORECLASS_H
