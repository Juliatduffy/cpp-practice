#include <iostream>
using namespace std;

int main(){
    long n, best;
    long top[3] = {};
    unordered_map<int,int> map;
    while (cin >> n){
        map[n]++;
    }
    for(int i = 0; i<3; i++){
        long bestcount = INT_MAX;
        for(const auto kvp : map){
            long count = kvp.second;
            long num = kvp.first;
            if(count < bestcount){
                bestcount = count;
                best = num;
            }
        }
        top[i] = best;
        map.erase(best);
    }
    // cout<< top[0]; 281965740
    // cout << top[1];
    // cout << top[2];
    long long product = top[0] * top[1] * top[2];
    cout << product << endl;
}