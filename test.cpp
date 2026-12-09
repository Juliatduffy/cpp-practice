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
    string idx;
    cin >> idx;

    
    __int128 n = atoint128_t(idx);// + 100000000000000;
    while(startIdx >= s.size()){
        __int128 tn = (sqrt(8*(n - 5) + 1) - 1) / 2;
        __int128 nearest_root = (tn) * ((tn) + 1) / 2;
        // nearest root + tn will be the first character iin that sequence
        // and our character will be however many away from that
        int sequence_start = tn + nearest_root; // has value of startIdx of tn
        int diff = sequence_start - (n - s.size());
        // start idx = find perfect root idx then subtract difference 
        int startIdx = tn + diff;
        print(startIdx);
    }
}

// fml 

/*
wsgmctdp
1568
16

abcde
60
8
*/