#include "TapeChar.h"
TapeChar::TapeChar(){}
TapeChar::TapeChar(char name){
    c = name;
}
char TapeChar::getC(){
    return c;
}
void TapeChar::showSelf(){
    cout << c;
}
bool TapeChar::operator== (const TapeChar& tapechar)const{
    return this->c == tapechar.c;
}
bool TapeChar::operator!= (const TapeChar& tapechar)const{
    return this->c != tapechar.c;
}