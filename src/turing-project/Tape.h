#ifndef TAPE_H
#define TAPE_H
#include <iostream>
#include <string.h>
#include <vector>
#include "State.h"
#include "TapeChar.h"
using namespace std;

class Tape{
    string tape;
    int pointer;
    int zero;
    public:
    Tape();
    Tape(string line);
    void update(char c);
    void move(char dir);
    string getLine();
    char getPointChar();
    int getPointer();
    void showSelf();
    int getZero();
};
#endif