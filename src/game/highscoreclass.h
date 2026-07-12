// Reconstructed declaration of Super Hexagon's `highscoreclass`: one leaderboard
// entry (a name and its score). The only non-trivial member is the name string,
// which the destructor releases.
#ifndef PLAYAGON_HIGHSCORECLASS_H
#define PLAYAGON_HIGHSCORECLASS_H

#include <string>

class highscoreclass {
public:
    std::string name;   // 0x00
    int         score;  // 0x18

    ~highscoreclass();
};

#endif  // PLAYAGON_HIGHSCORECLASS_H
