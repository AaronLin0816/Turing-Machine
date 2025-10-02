#include <iostream>
#include "delta.h"
#include "InputChar.h"
#include <fstream>
#include <sstream>
using namespace std;

map<int, State> loadQ(string url);
map<int, InputChar> loadS(string url);
map<int, TapeChar> loadG(string url);
State loadStart(string url);
TapeChar loadBlank(string url);
map<int, State> loadFinal(string url);
int loadN(string url);
map<int, Delta> loadDeltas(string url);