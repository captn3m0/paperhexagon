// Super Hexagon `scoreclass` — local score bookkeeping.
//
// The original class wrapped an online Scoreoid leaderboard client (async HTTP
// via ofxHttpUtils). That networking path has been removed — it was never
// functional on this build (placeholder credentials, an unconstructed client
// slot) and the port is offline by design. What remains is the local score
// model: `username`, the leaderboard row arrays the UI reads, and the
// platform-integration hooks the GOG build ships as empty stubs.
#include "scoreclass.h"
#include <iostream>
#include "ofMain.h"
#include "ofxXmlSettings.h"
#include <string>
#include <vector>
#include <map>

// Idle at construction: rank defaults to 1, flags[2..3] set / flags[0..1] clear.
// The former HTTP request bookkeeping (reqmethod/responseready/reqstate) is kept
// zeroed — the leaderboard-display code still reads it.
scoreclass::scoreclass()
    : flags{0, 0, 1, 1},
      myrank(1),
      field_3e94(1),
      flag_3ea0(0),
      reqmethod(0),
      flag_3fb0(0),
      responseready(0),
      reqstate(0) {}

// Platform leaderboard / achievement hooks. On the Linux (GOG) build these are
// empty, each compiling to a bare `rep ret`. They were the entry points to the
// online score API; the networking behind them has been removed.
void scoreclass::uploadscore(int) {}
void scoreclass::downloadscore() {}
void scoreclass::updatescoreapi() {}
void scoreclass::resetAchievements() {}
void scoreclass::opengamecenter(int) {}
void scoreclass::showAchievements() {}
void scoreclass::callonwake() {}
void scoreclass::callonsleep() {}
void scoreclass::reportAchievement(int) {}

// All members are destroyed implicitly in reverse declaration order (the two
// 500-row row arrays, the response XML, the working strings/vectors/map,
// username). The _httpslot blob was never constructed, so it is left alone.
scoreclass::~scoreclass() {
}

// Steam leaderboard name for a stage rank (1..5), else the base board. A static
// name lookup — no network involved; kept for the leaderboard UI.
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

// Clear the local leaderboard request state.
void scoreclass::resetleaderboards() {
    flags[0] = 0;
    flags[1] = 0;
    reqstate = 0;
    reqcount = 0;
    numplayers = 0;
}
