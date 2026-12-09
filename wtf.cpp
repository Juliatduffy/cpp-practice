#include <iostream>
using namespace std;

int main(){

    int N = 5;
    int i = 0;
        for (int j = i; j < N; j++) {
            for (int k = i; k <= j; k++)
                printf("k = %d i = %d\n", k, i);
        }
    
    return 0;
}