#include <iostream>
using namespace std;

int main(){
    int t, prev, curr;
    string n;
    cin >> t;
    int arr[t];

    for(int i = 0; i < t; i++){
        cin >> arr[i];
    }

    for(int i = 0; i < t; i++){
        string x = std::to_string(arr[i]);
        int valid = 1;

        for(int j = 0; j < x.size(); j++){
            curr = x[j] - '0';

            if(valid && j != x.size()-1 && x[j] == '9'){
                cout << "-1" << endl;
                valid = 0;
            }
            if(j != 0){
                x[i] = prev + 1 + '0';
            }

            prev = x[i] - '0';
        }
        if(valid) cout << x << endl;

    }

       
}
    


