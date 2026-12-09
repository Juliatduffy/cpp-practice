#include <iostream>
using namespace std;
using std::cin;
#include <sstream>
#include <unordered_set>
#include <vector>
#include <string>

/*

2 5
BERRY -G---
APPLE ---YY
MELON
BERRY
LEMON
LIMES
APPLE


*/

int main() {
  int a, b;
  cin >> a >> b;

    unordered_map<int, unordered_set<char>> not_present;
    unordered_map<int, unordered_set<char>> present;

    for (int i=0; i < a; i++)
    {
        std::string line;
        cin >> line;
        for(int j = 7; j < 12; j++){
            cout << line[j];
        }
    }
}

