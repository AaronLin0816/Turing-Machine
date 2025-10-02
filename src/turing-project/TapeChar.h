#ifndef TAPECHAR_H
#define TAPECHAR_H
#include <iostream>
#include <string.h>
using namespace std;

class TapeChar{
    char c;
    public:
    TapeChar();
    TapeChar(char name);
    char getC();
    void showSelf();
    bool operator== (const TapeChar& tapechar)const;
    bool operator!= (const TapeChar& tapechar)const;
};

#endif