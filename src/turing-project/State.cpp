#include "State.h"
State::State(){}
State::State(string name){
    stateName = name;
}
string State::getStateName(){
    return stateName;
}
void State::showSelf(){
    cout << stateName;
}
void State::setName(string name){
    stateName = name;
}