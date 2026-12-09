#include <iostream>
#include <string>
#include <sstream>
#include <string>
#include <stdexcept>
using namespace std;

// stole this from stack overflow teehee
__int128_t stoint128_t(std::string const & in)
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
    string seed, idx, len;
    cin >> seed >> idx >> len;
    __int128 n = stoint128_t(idx) - 1 + 100000000000000;
    for(__int128 i = n; i < stoi(len) + n; i++){
        __int128 startIdx = i;
        while(startIdx >= seed.size()){
            __int128 tn = (sqrt(8*(startIdx - seed.size()) + 1) - 1) / 2;
            __int128 nearest_root = (tn) * ((tn) + 1) / 2 + seed.size();
            __int128 sequence_start = nearest_root + tn;
            __int128 diff = sequence_start - startIdx;
            startIdx = tn + diff;
        }
        cout << seed[startIdx];
    }
    return 0;
}
