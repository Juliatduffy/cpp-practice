#include <iostream>
#include <string>
#include <sstream>
using namespace std;

int main () {
    string seed, pwdstart, pwdlen;

    getline(cin, seed);
    getline(cin, pwdstart);
    getline(cin,  pwdlen);

    seed = seed.substr(6);
    pwdstart = pwdstart.substr(16);
    pwdlen = pwdlen.substr(17);

    int startIdx = stoi(pwdstart);
    int len = stoi(pwdlen);

    for(int i = 0; i < seed.size() && seed.size() < startIdx + len; i++){
        string sub = seed.substr(i, i+1);
        reverse(sub.begin(), sub.end());
        seed.append(sub);
    }
    cout << seed.substr(startIdx-1, len) << endl;
}

// fml 