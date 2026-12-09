#include <iostream>
#include <string>
#include <sstream>
#include <string>
#include <stdexcept>
using namespace std;


void print(__int128 n) {
    if (n < 0) { std::cout << '-'; n = -n; }
    if (n > 9) print(n / 10);
    std::cout << (char)(n % 10 + '0');
}

__int128_t atoint128_t(std::string const & in)
{
    __int128_t res = 0;
    for (size_t i = 0; i < in.size(); ++i)
    {
        const char c = in[i];
        res *= 10;
        res += c - '0';
    }
    return res;
}

int main () {
    string s, idx, l;
    cin >> s >> idx >> l;
    int len = stoi(l);
    __int128 n = atoint128_t(idx) - 1 + 100000000000000;
    for(__int128 i = n; i < len + n; i++){
        __int128 startIdx = i;
        while(startIdx >= s.size()){
            __int128 tn = (sqrt(8*(startIdx - s.size()) + 1) - 1) / 2;
            __int128 nearest_root = (tn) * ((tn) + 1) / 2 + s.size();
            __int128 sequence_start = nearest_root + tn;
            __int128 diff = sequence_start - startIdx;
            // start idx = find perfect root idx then subtract difference 
            startIdx = tn + diff;
        }
        cout << s[startIdx];
    }
    return 0;
}

// fml 

/*
wsgmctdp
1568
16
// act: pdtcsgcmgdtcmwpd
// exp: pdtcsgcmgdtcmwpd

wsgmctdp
1568
16

abcde
0
200
// exp: edebcaac
// caacbede
// act: edccaede
// edccaedebcaedccaede
// edccaedebcaedccaedebbedccaedcbedcccaedebcaedccaede%
// dcbedccaabcaedccaedebbedccaedcbedccadebcaedccaedebb
   edccaedcbedccaedebcaedccaedebbedccaedcbedcccaedebcae
   dccaedebbedccaedcbedcdccaedebcaedccaedebbedccaedcbea
   cdccaedebcaedccaedebbedccaedcbbcaecdccaedebc

abcde
12
4

*/