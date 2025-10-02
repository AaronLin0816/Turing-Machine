#include "delta.h"
Delta::Delta(){};
Delta::Delta(State currState, State newState, map<int, TapeChar> currChars, map<int, TapeChar> NewChars, string dirs){
    this->currState = currState;
    this->newState = newState;
    this->currChars = currChars;
    this->NewChars = NewChars;
    this->dirs = dirs;
}
State Delta::getCurrState(){
    return currState;
}
State Delta::getNewState(){
    return newState;
}
map<int, TapeChar> Delta::getCurrChars(){
    return currChars;
}
map<int, TapeChar> Delta::getNewChars(){
    return NewChars;
}
string Delta::getDirs(){
    return dirs;
}
void Delta::showSelf(){
    currState.showSelf();
    for (int i = 0;i < currChars.size();i++){
        currChars[i].showSelf();
    }
    for (int i = 0;i < NewChars.size();i++){
        NewChars[i].showSelf();
    }
    cout << dirs;
    newState.showSelf();
    cout << endl;
}