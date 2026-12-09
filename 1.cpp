#include <iostream>
using namespace std;

int main(){
    long r,n;
    cin >> r;
    for(int k = 0; k < r; k++) {
        cin >> n;
        for(long i = 0; i < n; i++){
            for(long j = 0; j < n; j++){
                if(j == n - 1) {
                    if(i == n-2) cout << "C";
                    else cout << ".";
                    cout << endl;
                }
                else if(i == n - 1) {
                    if(j == n-2) cout << "C";
                    else cout << ".";
                }
                else {
                    cout << ".";
                }

            }
        }
    }
}