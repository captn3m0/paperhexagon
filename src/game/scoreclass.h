// Reconstructed declaration of Paper Hexagon's `scoreclass`. Field offsets come
// from the disassembly; the OF/STL member sizes match the original layout (see
// NEXT.md), so these are named members. scoreclass wrapped the online scoreboard
// / achievement client, but the networking has been removed: the platform hooks
// are empty stubs and the former HTTP scaffolding (the request form vectors, the
// response body/state) survives only as inert local data the leaderboard UI
// still reads. The unconstructed client-slot blob is gone.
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

    char flags[4];                        // status flags ([2]=[3]=1, [0]=[1]=0)
    row  boardA[500];                     // local scores
    row  boardB[500];                     // leaderboard rows the UI displays
    int  reqcount;
    int  numplayers;                      // players in a leaderboard reply
    int  myrank;
    int  field_3e94;
    char flag_3ea0;
    ofxXmlSettings xml;                   // response parser
    // Former HTTP request scaffolding. The networking is gone, so these are now
    // inert local data (the leaderboard UI still reads some of them).
    std::string responsebody;
    int  reqmethod;
    std::string form_action;
    std::string form_name;
    std::vector<std::string> form_names;
    std::vector<std::string> form_values;
    std::map<std::string, std::string> form_map;
    char flag_3fb0;
    int  responseready;
    std::string username;
    int  reqstate;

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
