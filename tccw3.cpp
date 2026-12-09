#include <iostream>
#include <unordered_set>
using namespace std;

int main(){
    int n,start,end;
    int min = 366;
    int max = 0;
    cin >> n;
    unordered_set<int> seen(n);
    for(int i = 0; i < n; i++){
        cin >> start >> end;
        for(int i = start; i <= end; i++){
            if(seen.find(i) == seen.end()) {
                seen.insert(i);
            }
        }
    }
    
    cout << seen.size();

}