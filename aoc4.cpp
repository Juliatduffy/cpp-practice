#include <iostream>
#include <unordered_set>

using namespace std;

vector<char> colors = {'r', 'o', 'y', 'g', 'b', 'v'};


int main(){
    string barcode, line;
    long ans = 0;

    while (cin >> line){
        barcode+= line;
    }
    unordered_set<char> unique_chars;
    vector<pair<char,int>> all_chars;

    for(int i = 0; i < barcode.size(); i++){
        if(barcode[i] != '?') {
            unique_chars.insert(barcode[i]);
            all_chars.push_back(make_pair(barcode[i], i));
        }
    }
    
    int min_len = unique_chars.size();
    int max_len = barcode.size();

    if (min_len == max_len) ans = max_len;
    else if(min_len > 1) {
        for(int size = min_len; size <= max_len; size++){
                vector<char> res(size);
                bool valid = true;
                ans = size;

                for(pair<char, int> p : all_chars){
                    int res_idx = p.second % size;
                    if(res[res_idx] && res[res_idx] != p.first){
                        valid = false;
                        break;
                    }
                    else res[res_idx] = p.first;
                }

                if (valid){
                    break;
                }
        }
    }
    else ans = 1;
    cout << ans << endl;
}