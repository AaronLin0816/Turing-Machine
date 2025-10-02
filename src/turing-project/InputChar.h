#ifndef INPUTCHAR_H
#define INPUTCHAR_H
#include <iostream>
#include <string.h>
using namespace std;

class InputChar{
    char c;
    public:
    InputChar();
    InputChar(char name);
    char getC();
    void showSelf();
};

#endif