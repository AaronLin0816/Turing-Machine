#include "check.h"
#include <cassert>
#define FLAG 0
#define ERROR(flag, s) if (flag){cout << s << endl;}

        

/*
    Cut the blank before the first character.
*/
string cutBlank(string line){
    int index = 0;
    int length = line.size();
    while(line[index] == ' '){
        index++;
    }
    return line.substr(index, length - index);
}


/*
    Count the space.
*/
int countSpace(string line){
    int num = 0;
    for (int i = 0; i < line.size(); i++){
        if (line[i] == ' '){
            num++;
        }
    }
    return num;
}


/*
    Judge if the string matches the RE.
*/
bool JudgeRE(string line){
    
    regex re1("#(Q|F)=\\{([A-Za-z0-9_]+,)*[A-Za-z0-9_]+\\}(;.*)?");
    regex re2("#S=\\{([^\\s,;\\{\\}\\*_],)*[^\\s,;\\{\\}\\*_]\\}(;.*)?");
    regex re3("#q0=[A-Za-z0-9_]+(;.*)?");
    regex re4("#B=_(;.*)?");
    regex re5("#N=[0-9]+(;.*)?");
    regex re6("#G=\\{([^\\s,;\\{\\}\\*],)*[^\\s,;\\{\\}\\*_]\\}(;.*)?");
    //assert(regex_match("", re1) || regex_match(line, re2));
    if (regex_match(line, re1) || regex_match(line, re2) || regex_match(line, re3) || regex_match(line, re4) || regex_match(line, re5) || regex_match(line, re6)){
        return true;
    }
    else{
        fprintf(stderr,"syntax error\n"); 
        ERROR(FLAG, line);
        return false;
    }
}


/*
    Erase all the space.
*/
string trim(string line){
    int index = 0;
    string res = line;
    while(index < res.size()){
        if (res[index] == ' '){
            res = res.erase(index,1);
            index = index == 0 ? 0 : index-1;
        }
        else{
            index++;
        }
    }
    return res;
}

bool Check(string url){
    ifstream in(url, ios::in);
    string line;
    if (!in.is_open()){
        //cout << "File can not be opened.";
        return false;
    }
    int lineNum = 0;
    while(!in.eof()){
        getline(in, line);
        line = cutBlank(line);
        if (line[0] == ';' || line.empty()){
            continue;
        }
        else{
            lineNum++;
            if (lineNum <= 7) {
                line = trim(line);
                if (!JudgeRE(line)){
                    return false;
                }
            }
            else{
                if (countSpace(line) == 4){
                    return true;
                }
                else{
                    fprintf(stderr,"syntax error\n"); 
                    return false;
                }
            }        
        }
    }
    in.close();
    return true;
}