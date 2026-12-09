#include <iostream>
using namespace std;

int main(){
    long n;
    cin >> n;
    long prev = 0, curr = 0, next = 0, count =0;
    for(long i = 0; i < n; i++) {
        cin >> next;
        if(i >= 2 && (next - curr) < (curr - prev)){
            count++;
        }
        prev = curr;
        curr = next;
    }
    cout << count;
}