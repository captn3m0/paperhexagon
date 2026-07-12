// Super Hexagon `scoreclass` — matched method implementations.
//
// Verify with:  tools/match.py build src/game/scoreclass.cpp --update
#include "scoreclass.h"
#include <iostream>
#include "ofMain.h"
#include "ofxXmlSettings.h"
#include "ofxHttpUtils.h"
#include <string>
#include <vector>
#include <map>
#include <new>

// Two arrays of 500 leaderboard rows (name + two ints) at +0x8 and +0x1f48, the
// response XML (0x3ea8) and HTTP client (0x3fc0), plus request bookkeeping.
scoreclass::scoreclass() {
    char *self = reinterpret_cast<char *>(this);
    for (int i = 0; i < 500; i++) {
        new (self + 0x8 + (long)i * 0x10) std::string("ERROR");
        *reinterpret_cast<int *>(self + 0x8 + (long)i * 0x10 + 8) = 0;
        *reinterpret_cast<int *>(self + 0x8 + (long)i * 0x10 + 0xc) = 0;
    }
    for (int i = 0; i < 500; i++) {
        new (self + 0x1f48 + (long)i * 0x10) std::string("ERROR");
        *reinterpret_cast<int *>(self + 0x1f48 + (long)i * 0x10 + 8) = 0;
        *reinterpret_cast<int *>(self + 0x1f48 + (long)i * 0x10 + 0xc) = 0;
    }
    new (self + 0x3ea8) ofxXmlSettings();
    new (self + 0x3f30) std::string();
    new (self + 0x3f40) std::string();
    new (self + 0x3f48) std::string();
    // empty intrusive list of pending responses (self-referential sentinel)
    *reinterpret_cast<int *>(self + 0x3f88) = 0;
    *reinterpret_cast<void **>(self + 0x3f90) = 0;
    *reinterpret_cast<void **>(self + 0x3fa8) = 0;
    *reinterpret_cast<char **>(self + 0x3f98) = self + 0x3f88;
    *reinterpret_cast<char **>(self + 0x3fa0) = self + 0x3f88;
    *reinterpret_cast<int *>(self + 0x3f38) = 0;
    self[0x3fb0] = 0;
    /* SCOPE-CUT: score — the real ofxHttpUtils (ofThread + Poco, 520 bytes)
       does not fit the original layout's 0x190-byte slot here (self+0x3fc0 =
       gameclass+0x9720 when embedded at gameclass+0x5760); its ctor overflows
       into the username string @gameclass+0x98b0 and the assignment in
       gameclass_ctor.inl then faults. Every port call site into it is
       SCOPE-CUT, so leave the slot unconstructed — same rule as the gameclass
       ctor's own ofxHttpUtils slot @0x9720. */
    self[3] = 1;
    self[2] = 1;
    self[0x3ea0] = 0;
    self[0] = 0;
    self[1] = 0;
    *reinterpret_cast<int *>(self + 0x4158) = 0;
    *reinterpret_cast<int *>(self + 0x3fb8) = 0;
    *reinterpret_cast<int *>(self + 0x3e90) = 1;
    *reinterpret_cast<int *>(self + 0x3e94) = 1;
}

// Online score / achievement hooks. On the Linux (GOG) build these are empty,
// each compiling to a bare `rep ret`.
void scoreclass::uploadscore(int) {}
void scoreclass::downloadscore() {}
void scoreclass::updatescoreapi() {}
void scoreclass::resetAchievements() {}
void scoreclass::opengamecenter(int) {}
void scoreclass::showAchievements() {}
void scoreclass::callonwake() {}
void scoreclass::callonsleep() {}

// Release everything the constructor built: the HTTP client, the response
// vectors/map, the working strings, the response XML, and both 500-row arrays.
scoreclass::~scoreclass() {
    typedef std::string Str;
    typedef std::vector<std::string> Vec;
    typedef std::map<std::string, std::string> Map;
    char *self = reinterpret_cast<char *>(this);
    reinterpret_cast<Str *>(self + 0x4150)->~Str();
    // SCOPE-CUT: the ofxHttpUtils slot @0x3fc0 was never constructed (see the
    // ctor), so it is not destroyed here either.
    reinterpret_cast<Vec *>(self + 0x3f50)->~Vec();
    reinterpret_cast<Vec *>(self + 0x3f68)->~Vec();
    reinterpret_cast<Map *>(self + 0x3f80)->~Map();
    reinterpret_cast<Str *>(self + 0x3f48)->~Str();
    reinterpret_cast<Str *>(self + 0x3f40)->~Str();
    reinterpret_cast<Str *>(self + 0x3f30)->~Str();
    reinterpret_cast<ofxXmlSettings *>(self + 0x3ea8)->~ofxXmlSettings();
    for (int i = 499; i >= 0; i--)
        reinterpret_cast<Str *>(self + 0x1f48 + (long)i * 0x10)->~Str();
    for (int i = 499; i >= 0; i--)
        reinterpret_cast<Str *>(self + 0x8 + (long)i * 0x10)->~Str();
}

// Submit a score to the Scoreoid API: build the POST form (parallel name/value
// vectors @0x3f50/0x3f68), point it at the createScore endpoint, and queue it.
void scoreclass::reportScore(int score, int difficulty) {
    ofLogNotice("scoreid") << "reportScore: t=" << score << ", tim=" << difficulty;
    char *self = reinterpret_cast<char *>(this);
    std::vector<std::string> &names  = *reinterpret_cast<std::vector<std::string> *>(self + 0x3f50);
    std::vector<std::string> &values = *reinterpret_cast<std::vector<std::string> *>(self + 0x3f68);
    names.clear();
    values.clear();
    *reinterpret_cast<int *>(self + 0x3f38) = 1;                 // POST
    names.push_back("api_key");    values.push_back("b6bfe248d3314b28a4dfb9cff9418240cb7566cf");
    names.push_back("game_id");    values.push_back("gZ3YaeAwn");
    names.push_back("response");   values.push_back("XML");
    names.push_back("score");      values.push_back(ofToString(score));
    names.push_back("username");   values.push_back(*reinterpret_cast<std::string *>(self + 0x4150));
    names.push_back("difficulty"); values.push_back(ofToString(difficulty));
    *reinterpret_cast<std::string *>(self + 0x3f40) = "http://www.scoreoid.com/api/createScore";
    reinterpret_cast<ofxHttpUtils *>(self + 0x3fc0)->addForm(
        *reinterpret_cast<ofxHttpForm *>(self + 0x3f40));
}

// Register the response listener and start the async HTTP client thread.
void scoreclass::init() {
    ofLogNotice("scoreid") << "init";
    char *self = reinterpret_cast<char *>(this);
    ofxHttpUtils *http = reinterpret_cast<ofxHttpUtils *>(self + 0x3fc0);
    ofAddListener(http->newResponseEvent, this, &scoreclass::newResponse);
    http->start();
}

// Request the top 100 scores for a difficulty from Scoreoid (async; the reply is
// handled in newResponse / processleaderboards).
void scoreclass::getleaderboard(int difficulty) {
    ofLogNotice("scoreid") << "getleaderboard: " << difficulty;
    char *self = reinterpret_cast<char *>(this);
    std::vector<std::string> &names  = *reinterpret_cast<std::vector<std::string> *>(self + 0x3f50);
    std::vector<std::string> &values = *reinterpret_cast<std::vector<std::string> *>(self + 0x3f68);
    names.clear();
    values.clear();
    *reinterpret_cast<int *>(self + 0x3f38) = 1;    // POST
    *reinterpret_cast<int *>(self + 0x3fb8) = 0;    // no response yet
    *reinterpret_cast<int *>(self + 0x4158) = 1;    // request pending
    names.push_back("api_key");    values.push_back("b6bfe248d3314b28a4dfb9cff9418240cb7566cf");
    names.push_back("game_id");    values.push_back("gZ3YaeAwn");
    names.push_back("response");   values.push_back("XML");
    names.push_back("order_by");   values.push_back("score");
    names.push_back("order");      values.push_back("desc");
    names.push_back("limit");      values.push_back("100");
    names.push_back("difficulty"); values.push_back(ofToString(difficulty));
    *reinterpret_cast<std::string *>(self + 0x3f40) = "http://www.scoreoid.com/api/getBestScores";
    reinterpret_cast<ofxHttpUtils *>(self + 0x3fc0)->addForm(
        *reinterpret_cast<ofxHttpForm *>(self + 0x3f40));
}

// Parse a getBestScores XML reply into the leaderboard array (entries at 0x1f48,
// stride 0x10: username string + score int), and note our own rank if present.
void scoreclass::processleaderboards() {
    ofLogNotice("scoreid") << "processleaderboards";
    char *self = reinterpret_cast<char *>(this);
    ofxXmlSettings &xml = *reinterpret_cast<ofxXmlSettings *>(self + 0x3ea8);
    if (!xml.pushTag("scores"))
        return;
    int n = xml.getNumTags("player");
    *reinterpret_cast<int *>(self + 0x3e8c) = n;
    *reinterpret_cast<int *>(self + 0x3e94) = -1;
    *reinterpret_cast<int *>(self + 0x3e90) = -1;
    std::string &myname = *reinterpret_cast<std::string *>(self + 0x4150);
    for (int i = 0; i < n; i++) {
        char *entry = self + (long)(i + 500) * 0x10 + 8;          // 0x1f48 + i*0x10
        std::string name = xml.getAttribute("player", "username", std::string("PLAYER"), i);
        *reinterpret_cast<std::string *>(entry) = name;
        *reinterpret_cast<int *>(entry + 8) = xml.getAttribute("player", "score", 0, i);
        if (name == myname)                                       // remember our rank
            *reinterpret_cast<int *>(self + 0x3e90) = i;
    }
    xml.popTag();
}

// Steam leaderboard name for a stage rank (1..5), else the base board.
const char *scoreclass::getleaderboardname(int i) {
    static const char *const names[5] = {
        "LEADERBOARD_HEXAGONER",
        "LEADERBOARD_HEXAGONEST",
        "LEADERBOARD_HYPERHEXAGON",
        "LEADERBOARD_HYPERHEXAGONER",
        "LEADERBOARD_HYPERHEXAGONEST",
    };
    if ((unsigned)(i - 1) < 5)
        return names[i - 1];
    return "LEADERBOARD_HEXAGON";
}

void scoreclass::reportAchievement(int id) {
    ofLogNotice("scoreid") << "reportAchievement: " << id;
}

void scoreclass::resetleaderboards() {
    ofLogNotice("scoreid") << "resetleaderboards";
    char *self = reinterpret_cast<char *>(this);
    self[0] = 0;
    self[1] = 0;
    *reinterpret_cast<int *>(self + 0x4158) = 0;
    *reinterpret_cast<int *>(self + 0x3e88) = 0;
    *reinterpret_cast<int *>(self + 0x3e8c) = 0;
}

// HTTP response callback: stash the body (0x3f30), parse it as XML (0x3ea8),
// flag "response arrived" (0x3fb8), and advance the request state machine.
void scoreclass::newResponse(ofxHttpResponse &response) {
    ofLogNotice("scoreid") << "newResponse";
    char *self = reinterpret_cast<char *>(this);
    std::string &body = *reinterpret_cast<std::string *>(self + 0x3f30);
    body = response.responseBody;
    reinterpret_cast<ofxXmlSettings *>(self + 0x3ea8)->loadFromBuffer(body);
    *reinterpret_cast<int *>(self + 0x3fb8) = 1;
    if (*reinterpret_cast<int *>(self + 0x4158) == 1)
        *reinterpret_cast<int *>(self + 0x4158) = 6;
}
