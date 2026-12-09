#include <iostream>
using namespace std;

int main() {
    int n;
    std::cin >> n;

    int one = n / 1000;
    int two = (n  - one * 1000) / 100;
    int three = (n - one * 1000 - two * 100)/ 10;
    int four = n - one * 1000 - two * 100 - three * 10;

    
    int div = 8;
    for(int i = 0; i < 4; i++){
        char a = '.', b = '.', c = '.', d = '.';
        if(one >= div){
            one -= div;
            a = '*';
        }
        if(two >= div){
            two -= div;
            b = '*';
        }
        if(three >= div){
            three -= div;
            c = '*';
        }
        if(four >= div){
            four -= div;
            d = '*';
        }
        div/=2;
        std::cout << a << " " << b << "   " << c << " " << d << std::endl;
    }
}