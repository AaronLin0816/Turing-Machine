#include "load.h"
/*
    Get the line in the token.
*/
string getInToken(string line){
    string res;
    int indexStart = -1;
    int indexEnd = -1;
    for (int i = 0;i < line.size();i++){
        if (i > 0 && line[i-1] == '{'){ 
            indexStart = i;
        }
        if (i < line.size() - 1 && line[i+1] == '}'){
            indexEnd = i;
        }
    }
    for (int j = indexStart; j <= indexEnd; j++){
        res += line[j];
    }
    return res;
}


map<int, State> loadQ(string url){
    ifstream in(url, ios::in);
    string buffer;
    map<int, State> res;
    if (!in.is_open()){
        return res;
    }
    int index = 0;
    while(!in.eof()){
        if (buffer == "#Q"){
            string line;
            string name;
            getline(in, line);
            line = getInToken(line);
            line += '\n';
            for (int i = 0;i < line.size();i++){
                if (line[i] != ',' && line[i] != '\n'){
                    name += line[i];
                }
                else{
                    State s(name);
                    res.insert(pair<int, State>(index, s));
                    index++;
                    name = "";
                }
            }
            break;
        }
        in >> buffer;
    }
    in.close();
    return res;
}


map<int, InputChar> loadS(string url){
    string buffer;
    ifstream in(url, ios::in);
    map<int, InputChar> res;
    if (!in.is_open()){
        return res;
    }
    int index = 0;
    while(!in.eof()){
        if (buffer == "#S"){
            string line;
            char name;
            getline(in, line);
            line = getInToken(line);
            line += '\n';
            for (int i = 0;i < line.size();i++){
                if (line[i] != ',' && line[i] != '\n'){
                    name = line[i];
                }
                else{
                    InputChar c(name);
                    res.insert(pair<int, InputChar>(index, c));
                    index++;
                }
            }
            break;
        }
        in >> buffer;
    }
    in.close();
    return res;
}


map<int, TapeChar> loadG(string url){
    string buffer;
    ifstream in(url, ios::in);
    map<int, TapeChar> res;
    if (!in.is_open()){
        return res;
    }
    int index = 0;
    while(!in.eof()){
        if (buffer == "#G"){
            string line;
            char name;
            getline(in, line);
            line = getInToken(line);
            line += '\n';
            for (int i = 0;i < line.size();i++){
                if (line[i] != ',' && line[i] != '\n'){
                    name = line[i];
                }
                else{
                    TapeChar tc(name);
                    res.insert(pair<int, TapeChar>(index, tc));
                    index++;
                }
            }
            break;
        }
        in >> buffer;
    }
    in.close();
    return res;
}


State loadStart(string url){
    string buffer;
    ifstream in(url, ios::in);
    State res;
    while(!in.eof()){
        if (buffer == "#q0"){
            string line;
            string name;
            getline(in, line);
            int index = -1;
            for (int i = 0;i < line.size();i++){
                if (i >= 2 && line[i-2] == '='){
                    index = i;
                    break;
                }
            }
            for (int i = index;i < line.size();i++){
                name += line[i];
            }
            res.setName(name);
            break;
        }
        in >> buffer;
    }
    in.close();
    return res;
}


TapeChar loadBlank(string url){
    TapeChar res('_');
    return res;
}


map<int, State> loadFinal(string url){
    string buffer;
    ifstream in(url, ios::in);
    map<int, State> res;
    int index = 0;
    while(!in.eof()){
        if (buffer == "#F"){
            string line;
            string name;
            getline(in, line);
            line = getInToken(line);
            line += '\n';
            for (int i = 0;i < line.size();i++){
                if (line[i] != ',' && line[i] != '\n'){
                    name += line[i];
                }
                else{
                    State s(name);
                    res.insert(pair<int, State>(index, s));
                    index++;
                    name = "";
                }
            }
            break;
        }
        in >> buffer;
    }
    in.close();
    return res;
}


int loadN(string url){
    string buffer;
    ifstream in(url, ios::in);
    int res;
    while(!in.eof()){
        if (buffer == "#N"){
            string line;
            string name;
            getline(in, line);
            int index = -1;
            for (int i = 0;i < line.size();i++){
                if (i >= 2 && line[i-2] == '='){
                    index = i;
                    break;
                }
            }
            for (int i = index;i < line.size();i++){
                name += line[i];
            }
            res = stoi(name);
            break;
        }
        in >> buffer;
    }
    in.close();
    return res;
}


/*
    Find the blank that needed.
*/
int getBlankIndex(string line, int num){
    if (num == 0){
        return 0;
    }
    for (int i = 0;i < line.size();i++){
        if (line[i] == ' '){
            num--;
            if (num == 0){
                return i;
            }
        }
    }
    return -1;
}


/*
    Help to find the tail of a delta line.
*/
int getTial(string line){
    for (int i = 0;i < line.size();i++){
        if (line[i] == ';'){
            return i - 1;
        }
    }
    return line.size() - 1;
}


map<int, Delta> loadDeltas(string url){
    string buffer;
    ifstream in(url, ios::in);
    map<int, Delta> res;
    while(!in.eof()){
        if (buffer == "#N"){
            string line;
            getline(in, line);
            break;
        }
        in >> buffer;
    }
    int index = 0;
    while(!in.eof()){
        string line;
        if (buffer == ";" || buffer == "#N"){
            getline(in, line);
        }
        else{
            string deltaLine;
            getline(in, deltaLine);
            buffer += deltaLine;
            deltaLine = buffer;

            stringstream iss(deltaLine);
            string buffer;
            int count = 1;
            State currQ;
            map<int, TapeChar> currG;
            map<int, TapeChar> newG;
            string dir;
            State newQ;
            while(iss >> buffer && count <= 5){
                if (count == 1){
                    currQ.setName(buffer);
                }
                else if (count == 2){
                    for (int i = 0;i < buffer.size();i++){
                        TapeChar c(buffer[i]);
                        currG.insert(pair<int, TapeChar>(i, c));
                    }
                }
                else if (count == 3){
                    for (int i = 0;i < buffer.size();i++){
                        TapeChar c(buffer[i]);
                        newG.insert(pair<int, TapeChar>(i, c));
                    }
                }
                else if (count == 4){
                    dir = buffer;
                }
                else if (count == 5){
                    newQ.setName(buffer);
                }
                count++;
            }
            Delta delta(currQ, newQ, currG, newG, dir);
            res.insert(pair<int, Delta>(index, delta));
            index++;
        }
        in >> buffer;
    }
    return res;
}

