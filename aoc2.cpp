#include <iostream>
#include <unordered_set>
using namespace std;

vector<char> colors = {'r', 'o', 'y', 'g', 'b', 'v'};

unordered_map<char,int> counts;

int distance(char a, char b){
    if(a == b) return 6;
    int y = find(colors.begin(), colors.end(), a) - colors.begin();
    int x = y;
    while(colors[x % colors.size()]!= b){
        x++;
    }
    return x - y;
}

int main(){
    // roygbv
    string program;
    cin >> program;
    long p = 0;
    unordered_set<char> keys;

    for(int i = 0; i < program.size(); i++){
        counts[program[i]]++;
        if(keys.find(program[i]) == keys.end()){
            keys.insert(program[i]);
        }
    }

    char curr = 'r';
    int dist;
    char next;

    while(keys.size() > 0){
        // find furthest from curr, at first it will be r
        int furthest = 0;
        for(char key : keys){
            dist = distance(curr, key);
            if(dist > furthest){
                next = key;
                furthest = dist;
            }
        }
        keys.erase(next);
        // roygbv r oygbv r oygbv r oygbvroygbvroygbvroygbvroygbv
        p += furthest;
        p += 6 * (counts[next]-1);
        curr = next;
        
    }
   cout << p;
}