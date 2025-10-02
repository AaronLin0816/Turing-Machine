#ifndef DELTA_H
#define DELTA_H
#include <iostream>
#include <string.h>
#include <map>
#include "State.h"
#include "TapeChar.h"
using namespace std;

class Delta{
    State currState;
    State newState;
    map<int, TapeChar> currChars;
    map<int, TapeChar> NewChars;
    string dirs;
    public:
    Delta();
    Delta(State currState, State newState, map<int, TapeChar> currChars, map<int, TapeChar> NewChars, string dirs);
    State getCurrState();
    State getNewState();
    map<int, TapeChar> getCurrChars();
    map<int, TapeChar> getNewChars();
    string getDirs();
    void showSelf();
};

#endif