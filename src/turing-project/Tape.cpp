#include "Tape.h"

Tape::Tape(){}


Tape::Tape(string line){
    this->tape = line;
    this->pointer = 0;
    this->zero = 0;
}


void Tape::move(char c){
    if (tape.empty() || c == '*'){
        return;
    }
    if (c == 'l'){
        if (pointer == 0){
            tape = "_" + tape;
            zero += 1;
        }
        else{
            pointer--;
        }
    }
    else if (c == 'r'){
        if (pointer == tape.size()-1){
            tape += "_";
        }
        pointer++;
    }
}


string Tape::getLine(){
    return tape;
}


void Tape::update(char c){
    if (c == '*'){
        return ;
    }
    tape[pointer] = c;
}


char Tape::getPointChar(){
    return tape[pointer];
}


void Tape::showSelf(){
    string buff = tape;
    int start = 99999;
    int end = 0;
    for (int i = 0; i < tape.size(); i++){
        if (buff[i] != '_'){
            if (i < start){
                start = i;
            }
            if (i > end){
                end = i;
            }
        }
    }
    if (end >= start){
        int length = end - start + 1;
        buff = buff.substr(start, length);
        cout << buff << endl;
    }
    else{
        cout << endl;
    }
    
}

int Tape::getZero(){
    return zero;
}

int Tape::getPointer(){
    return pointer;
}