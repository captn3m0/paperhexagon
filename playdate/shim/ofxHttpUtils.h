// Playdate stub for ofxHttpUtils. The desktop build already SCOPE-CUT the
// whole HTTP path (the client slot is an unconstructed blob — see
// clean/src/game/scoreclass.cpp); these types exist only so scoreclass
// compiles. addForm() is a no-op and no response ever arrives.
#ifndef PLAYAGON_PD_OFXHTTPUTILS_H
#define PLAYAGON_PD_OFXHTTPUTILS_H

#include <string>
#include "ofMain.h"

class ofxHttpResponse {
public:
    std::string responseBody;
};

class ofxHttpForm {
public:
    std::string action;
    std::string name;
};

class ofxHttpUtils {
public:
    ofEvent<ofxHttpResponse> newResponseEvent;
    void addForm(ofxHttpForm &) {}
    void start() {}
};

#endif
