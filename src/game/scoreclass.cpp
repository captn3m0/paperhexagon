// Super Hexagon `scoreclass` — matched method implementations.
#include "scoreclass.h"
#include <iostream>
#include "ofMain.h"
#include "ofxXmlSettings.h"
#include "ofxHttpUtils.h"
#include <string>
#include <vector>
#include <map>
#include <new>

// Scoreoid leaderboard credentials. The shipped game embeds a live account key
// here; it is redacted to placeholders for public source release. Supply your
// own Scoreoid api_key/game_id to enable online leaderboards (see scoreoid.com).
static const char *const SCOREOID_API_KEY = "YOUR_SCOREOID_API_KEY";
static const char *const SCOREOID_GAME_ID = "YOUR_SCOREOID_GAME_ID";

// Two 500-row leaderboard arrays (boardA local, boardB downloaded), the response
// XML, working strings/vectors/map, plus request bookkeeping. The non-trivial
// members are constructed implicitly (rows via row::row() = "ERROR"/0/0); only
// the POD flags/counters need resetting here.
//
// SCOPE-CUT (score): the ofxHttpUtils client @0x3fc0 (self._httpslot) is a raw
// 0x190-byte blob left unconstructed — the real class is 0x208 and would
// overflow into `username`. Every call site into it is scope-cut.
// Idle at construction: no request in flight, rank defaults to 1. flags[2..3]
// start set, flags[0..1] clear.
scoreclass::scoreclass()
    : flags{0, 0, 1, 1},
      myrank(1),
      field_3e94(1),
      flag_3ea0(0),
      reqmethod(0),
      flag_3fb0(0),
      responseready(0),
      reqstate(0) {}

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

// All members are destroyed implicitly in reverse declaration order (the two
// 500-row arrays, the response XML, the working strings/vectors/map, username).
// The _httpslot blob was never constructed, so it is correctly left alone.
scoreclass::~scoreclass() {
}

// Submit a score to the Scoreoid API: build the POST form (parallel name/value
// vectors), point it at the createScore endpoint, and queue it.
void scoreclass::reportScore(int score, int difficulty) {
    ofLogNotice("scoreid") << "reportScore: t=" << score << ", tim=" << difficulty;
    form_names.clear();
    form_values.clear();
    reqmethod = 1;                                               // POST
    form_names.push_back("api_key");    form_values.push_back(SCOREOID_API_KEY);
    form_names.push_back("game_id");    form_values.push_back(SCOREOID_GAME_ID);
    form_names.push_back("response");   form_values.push_back("XML");
    form_names.push_back("score");      form_values.push_back(ofToString(score));
    form_names.push_back("username");   form_values.push_back(username);
    form_names.push_back("difficulty"); form_values.push_back(ofToString(difficulty));
    form_action = "http://www.scoreoid.com/api/createScore";
    // SCOPE-CUT: the form region @0x3f40 is modelled as separate members but is
    // physically the ofxHttpForm; the http client @_httpslot is unconstructed.
    static_cast<ofxHttpUtils *>(static_cast<void *>(_httpslot))->addForm(
        *static_cast<ofxHttpForm *>(static_cast<void *>(&form_action)));
}

// Register the response listener and start the async HTTP client thread.
void scoreclass::init() {
    ofLogNotice("scoreid") << "init";
    ofxHttpUtils *http = static_cast<ofxHttpUtils *>(static_cast<void *>(_httpslot));   // SCOPE-CUT slot
    ofAddListener(http->newResponseEvent, this, &scoreclass::newResponse);
    http->start();
}

// Request the top 100 scores for a difficulty from Scoreoid (async; the reply is
// handled in newResponse / processleaderboards).
void scoreclass::getleaderboard(int difficulty) {
    ofLogNotice("scoreid") << "getleaderboard: " << difficulty;
    form_names.clear();
    form_values.clear();
    reqmethod = 1;        // POST
    responseready = 0;    // no response yet
    reqstate = 1;         // request pending
    form_names.push_back("api_key");    form_values.push_back(SCOREOID_API_KEY);
    form_names.push_back("game_id");    form_values.push_back(SCOREOID_GAME_ID);
    form_names.push_back("response");   form_values.push_back("XML");
    form_names.push_back("order_by");   form_values.push_back("score");
    form_names.push_back("order");      form_values.push_back("desc");
    form_names.push_back("limit");      form_values.push_back("100");
    form_names.push_back("difficulty"); form_values.push_back(ofToString(difficulty));
    form_action = "http://www.scoreoid.com/api/getBestScores";
    static_cast<ofxHttpUtils *>(static_cast<void *>(_httpslot))->addForm(          // SCOPE-CUT slot
        *static_cast<ofxHttpForm *>(static_cast<void *>(&form_action)));
}

// Parse a getBestScores XML reply into the downloaded leaderboard (boardB:
// username + score), and note our own rank if present.
void scoreclass::processleaderboards() {
    ofLogNotice("scoreid") << "processleaderboards";
    if (!xml.pushTag("scores"))
        return;
    int n = xml.getNumTags("player");
    numplayers = n;
    field_3e94 = -1;
    myrank = -1;
    for (int i = 0; i < n; i++) {
        std::string name = xml.getAttribute("player", "username", std::string("PLAYER"), i);
        boardB[i].name = name;
        boardB[i].score = xml.getAttribute("player", "score", 0, i);
        if (name == username)                                     // remember our rank
            myrank = i;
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
    flags[0] = 0;
    flags[1] = 0;
    reqstate = 0;
    reqcount = 0;
    numplayers = 0;
}

// HTTP response callback: stash the body, parse it as XML, flag "response
// arrived", and advance the request state machine.
void scoreclass::newResponse(ofxHttpResponse &response) {
    ofLogNotice("scoreid") << "newResponse";
    responsebody = response.responseBody;
    xml.loadFromBuffer(responsebody);
    responseready = 1;
    if (reqstate == 1)
        reqstate = 6;
}
