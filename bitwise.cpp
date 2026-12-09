#include <iostream>
using namespace std;

int main (){

    // 0000 1011
    int x = 11;
    // 0000 0101
    int y = 5;

    cout << "x = " << x << endl;
    cout << "y = " << y << endl;

    // bitwise and ---------------
    int a = x & y;
    
    // 0000 1011
    // 0000 0101
    // ---------
    // 0000 0001
    cout << "x & y: " << a << endl;

    // bitwise or ---------------
    int b = x | y;
    
    // 0000 1011
    // 0000 0101
    // ---------
    // 0000 1111
    cout << "x | y: "<< b << endl;

    // bitwise xor ---------------
    int c = x ^ y;
    
    // 0000 1011
    // 0000 0101
    // ---------
    // 0000 1110
    cout << "x ^ y: " << c << endl;

    // bitwise not ---------------
    int d = ~x;
    
    // 0000 1011
    // ---------
    // 1111 0100 -> 1000 1100 (convert to two's complement)
    cout << "~x: " << d << endl;

    // shift left by 1 ---------------
    int e = x << 1;
    
    // 0000 1011
    // ---------
    // 0001 0110
    cout << "x << 1: " << e << endl;

    // shift right by 1 ---------------
    int f = x >> 1;

    // 0000 1011
    // ---------
    // 0000 0101
    cout << "x >> 1: " << f << endl;

    // bitwise xor (again) ---------------
    int g = x ^ x;
    
    // 0000 1011
    // 0000 1011
    // ---------
    // 0000 0000
    cout << "x ^ x: " << g << endl;
    return 0;

    /**
     * Notes:
     * 
     * If you shift left by n, you multiply the number by 2^n. Shifting right divides by 2^n.
     * 
     * ex: 
     * x = 11
     * x << 3 = 88
     * 
     * x = 8
     * x >> 3 = 1;
     * 
     * Remember that for shift operations, the sign bit is not disturbed.
     */
}