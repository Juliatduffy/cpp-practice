#include <iostream>
using namespace std;

int main(){

    cout << "single precision:" <<  endl;
    for(float i = 0; i < 1; i += 0.1){
        cout << i << endl;;
    }

    cout << endl;

    cout << "double precision:" <<  endl;
    for(double i = 0; i < 1; i += 0.1){
        cout << i<< endl;
    }

}