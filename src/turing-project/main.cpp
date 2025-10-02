#include <iostream>
#include <string.h>
#include "load.h"
#include "delta.h"
#include "check.h"
#include "Tape.h"
#include <assert.h>
#include <iomanip>
using namespace std;
#define DEBUG false
#define COUT(s1, s2) if (DEBUG){cout << s1 << s2 << endl;}

/*
    Judge if the input is legal.
*/
bool inS(map<int, InputChar> S, char c){
    for (int i = 0;i < S.size(); i++){
        if (S[i].getC() == c){
            return true;
        }
    }
    return false;
}

/*
    Judge if the State is legal.
*/
bool inQ(map<int, State>Q, State s){
    for (int i = 0; i < Q.size(); i++){
        if (Q[i].getStateName() == s.getStateName()){
            return true;
        }
    }
    return false;
}

/*
    Check if the  two Tape characters is matched.
*/
bool ifMatched(map<int, TapeChar>chars1, map<int, TapeChar>chars2, int N){
    string s1, s2;
    for (int i = 0;i < chars1.size(); i++){
        s1 += chars1[i].getC();
    }
    for (int i = 0;i < chars2.size(); i++){
        s2 += chars2[i].getC();
    }
    int length = N;
    int index = 0;
    while (index < length){
        if ((s1[index] == '*' && s2[index] != '_') || (s2[index] == '*' && s1[index] != '_')){
            index++;
            continue;
        }
        else{
            if (s1[index] != s2[index]){
                return false;
            }
            index++;
        }
    }
    return true;
}


/*
    If the next step is available.
*/
int currInDelta(map<int, Delta> deltas, State s, map<int, TapeChar> tape, int N){
    vector<int> index;bool flag = false;
    for (int i = 0; i < deltas.size(); i++){
        if (deltas[i].getCurrState().getStateName() == s.getStateName()){
            index.push_back(i);
        }
    }
    int res = 0;
    for (int i = 0; i < index.size(); i++){
        int buff = index[i];
        if (ifMatched(deltas[buff].getCurrChars(), tape, N)){
            res = buff;
            flag = true;
            break;
        }
    }
    if (flag){
        return res;
    }
    else{
        return -1;
    }
}


/*
    Get the first character that is not "_".
*/
int getFirstChar(string s){
    for (int i = 0; i < s.size(); i++){
        if (s[i] != '_'){
            return i;
        }
    }
    return -1;
}

/*
    Get the last character that is not "_".
*/
int getLastChar(string s){
    int end = -1;
    for (int i = 0;i < s.size(); i++){
        if (s[i] != '_' && i > end){
            end = i;
        }
    }
    return end;
}


/*
    Judge if the state is a final state.
*/
bool isFinal(State s, map<int, State> finals){
    for (int i = 0; i < finals.size(); i++){
        if (finals[i].getStateName() == s.getStateName()){
            return true;
        }
    }
    return false;
}

/*
    Do output of spaces.
*/
void outPutSpace(int num){
    for (int i = 0;i < num; i++){
        cout << " ";
    }
}


/*
    Get the real index.
*/
int getRealIndex(string s, int index){
    int i = 0;
    int record = 0;
    while (i < s.size())
    {
        if (s[i] != ' '){
            if (record == index){
                return i;
            }
            record++;
        }
        i++;
    }
    return -1;
}

int main(int argc, char* argv[]){
    if(argc == 1){
        return 1;
    }
    string arg;
    string url;
    bool v;
    arg = argv[1];
    int start = 0;
    if (argc == 2){
        if (arg == "--help" || arg == "-h"){
            cout << "usage: turing [-v|--verbose] [-h|--help] <tm> <input>" << endl;
            return 0;
        }
        else{
            cout << arg << ": " << "command not found" << endl;
            exit(1);
        }
    }
    else{
        if (arg[0] == '-'){
            if (arg == "--verbose" || arg == "-v"){
                url = argv[2];
                v = true;
                start = 3;
            }
            else{
                cout << arg << ": " << "command not found" << endl;
                exit(1);
            }
        }
        else{
            url = argv[1];
            v = false;
            start = 2;
        }
    }
    vector<string> inputs;
    for (int i = start;i < argc; i++){
        string s = argv[i];
        inputs.push_back(s);
    }
    if (!Check(url)){
        return 1;
    }

    //Load the tm to the programme.
    map<int, State> Q = loadQ(url);
    map<int, TapeChar> G  = loadG(url);
    map<int, InputChar> S = loadS(url);
    State q0 = loadStart(url);
    TapeChar B = loadBlank(url);
    map<int, State> F = loadFinal(url);
    int N = loadN(url);
    map<int, Delta> deltas = loadDeltas(url);

    //Simulate the tm.
    State curr = q0;
    vector<Tape> tapes;
    for (int i = 0; i < inputs.size(); i++){
        Tape tape(inputs[i]);
        tapes.push_back(tape);
    }
    int size = inputs.size();
    if (N > size){
        for (int i = 0; i < N - size; i++){
            Tape tape("_");
            tapes.push_back(tape);
        }
    }
    else if(N < size){
        fprintf(stderr,"illegal input string\n"); 
        //cout << "Too many inputs!" << endl;
        exit(1);
    }

    vector<string> ().swap(inputs);
    //Check if the input is legal. 
    int step = 0;
    bool accept = false;
    for (int i = 0; i < tapes.size(); i++){
        string input = tapes[i].getLine();
        for (int j = 0; j < input.size(); j++){
            char c = input[j];
            if (c != '_' && !inS(S, c)){
                if (v){
                    cout << "==================== ERR ====================" << endl;
                    cout << "Symble" << "\"" << c << "\"" << "in input is not defined in the set of input symbols." << endl;
                    cout << "Input: " << input << endl;
                    outPutSpace(7);outPutSpace(j);cout << "^" << endl;
                    cout << "==================== END ====================" << endl;
                }
                else{
                    fprintf(stderr,"illegal input string\n"); 
                }
                exit(1);
            }
        }
        if (v){
            cout << "Input: " << input << endl;
            cout << "==================== RUN ====================" << endl;
        }
    }
    //Initialize.
    map<int, TapeChar> currCharInit;
    for (int j = 0; j < N; j++){
        TapeChar c(tapes[j].getPointChar());
        currCharInit.insert(pair<int, TapeChar>(j, c));
    }
    int index = currInDelta(deltas, curr, currCharInit, N);

    while (index != -1){
        if (!inQ(Q, curr)){
            fprintf(stderr,"illegal input string\n");
            //cout << "Illegal state!" << endl;
            return 1;
        }
        if (v){
            cout << "Step   : " << step << endl;;
            cout << "State  : " << curr.getStateName() << endl;
            if (accept){
                cout << "Acc    : " << "Yes" << endl;
            }
            else{
                cout << "Acc    : " << "No" << endl;
            }
            for (int i = 0;i < N; i++){
                string currString = tapes[i].getLine();
                int buffer1 = getFirstChar(currString);
                int first, end;
                if (buffer1 == -1){
                    first = tapes[i].getPointer();
                }
                else{
                    first = (buffer1 < tapes[i].getPointer() ? buffer1 : tapes[i].getPointer());
                }
                int buffer2 = getLastChar(currString);
                if (buffer2 == -1){
                    end = tapes[i].getPointer();
                }
                else{
                    end = (buffer2 > tapes[i].getPointer() ? buffer2 : tapes[i].getPointer());
                }
                int length = end - first + 1;
                int start = first - tapes[i].getZero();
                cout << "Index" << i << " : ";
                int temp = start;
                for (int j = 0; j < length; j++){
                    cout << temp << " ";
                    temp++;
                }
                cout << endl;
                cout << "Tape" << i << "  : ";
                string recordString;int record = start;
                for (int j = first; j <= end; j++){
                    recordString += currString[j];                       
                    if ((record < 10 && record > 0) || record < 0){
                        recordString += " ";
                    }
                    else{
                        recordString += "  ";
                    }
                    record++;
                }
                cout << recordString <<endl;
                cout << "Head" << i << "  : ";
                int p = tapes[i].getPointer();
                int realIndex = getRealIndex(recordString, p);
                outPutSpace(realIndex);cout << "^" << endl;
            }
            cout << "---------------------------------------" << endl;
        }
        map<int, TapeChar> currChar;
        for (int j = 0; j < N; j++){
            TapeChar c(tapes[j].getPointChar());
            currChar.insert(pair<int, TapeChar>(j, c));
        }
        index = currInDelta(deltas, curr, currChar, N);
        if (index != -1){
            Delta d = deltas[index];
            map<int, TapeChar> newTapeChar = d.getNewChars();
            string dirs = d.getDirs();

            for (int i = 0;i < N; i++){
                tapes[i].update(newTapeChar[i].getC());
                tapes[i].move(dirs[i]);
            }

            curr = d.getNewState();
            if (isFinal(curr, F)){
                accept = true;
            }
            step++;
        }
        else{
            break;
        }
    }
    
    if (v){
        if (accept){
            cout << "ACCEPTED" << endl;
        }
        else{
            cout << "UNACCEPTED" << endl;
        }
        cout << "Result: "; tapes[0].showSelf();
        cout << "==================== END ====================" << endl;
    }
    else{
        if (accept){
            cout << "(ACCEPTED) ";
        }
        else{
            cout << "(UNACCEPTED) ";
        }
        tapes[0].showSelf();
    }
    return 0;
}