#include <iostream>
using namespace std;

int main(){
    int a;
    cin >> a;
    switch(a){
        case 1:
            cout<< "correct!" << endl;
            break; // need this 
        case 4:
            cout<< "correct!" << endl;
            break;
        default:
            cout << "incorrect..." << endl;
    }
    return 0;
}