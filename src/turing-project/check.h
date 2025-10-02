#include <iostream>
#include <string>
#include <string.h>
#include <fstream>
#include <regex>
using namespace std;
bool Check(string url);
string cutBlank(string line);
int countSpace(string line);
bool JudgeRE(string line);
string trim(string line);