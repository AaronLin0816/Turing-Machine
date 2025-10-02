#ifndef STATE_H
#define STATE_H
#include <iostream>
#include <string.h>
using namespace std;

class State{
    string stateName;
    public:
    State();
    State(string name);
    string getStateName();
    void setName(string name);
    void showSelf();
};

#endif
