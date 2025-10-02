#include "InputChar.h"
InputChar::InputChar(){}
InputChar::InputChar(char name){
    c = name;
}
char InputChar::getC(){
    return c;
}
void InputChar::showSelf(){
    cout << c ;
}