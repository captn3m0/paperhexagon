// Reconstructed declaration of Super Hexagon's `scoreclass`.
//
// scoreclass wraps online scores / achievements (Steam / Game Center). On the
// Linux build most of those entry points are compiled to empty stubs.
#ifndef PLAYAGON_SCORECLASS_H
#define PLAYAGON_SCORECLASS_H

class ofxHttpResponse;

class scoreclass {
public:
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

#endif  // PLAYAGON_SCORECLASS_H
