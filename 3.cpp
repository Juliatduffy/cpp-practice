#include <iostream>
using namespace std;
/*

3
6
9
67


*/
int main(){
    int curr, t;
    string n;
    cin >> t;

    for(int k = 0; k < t; k++){
        cin >> n;
        int prev = -1;

        for(int i = 0; i < n.size(); i++){

            curr = n[i] - '0';
            if(prev != -1){
                
                if(curr == 9 && i != n.size()-1) {
                    n = "e";
                    break;
                }

                if(prev != -1 && curr != prev + 1){
                    n[i] = prev + 1 + '0';
                }

                prev = n[i]  - '0';

            }
        }

        if(n == "e") cout << "-1" << endl;
        else cout << n << endl;

    }
}