#include <iostream>
using namespace std;
using std::cin;
using std::cout;
using std::endl;
using std::flush;


int main() {
  int t;
  char expected, ans = 'F';

  cin >> t;
  for(int i = 0; i < t; i++){
    for(int j = 0; j < 200; j++){
      cout << ans << flush;
      cin >> expected;
      if(ans == expected) {
        ans = ans == 'F' ? 'T' : 'F';
      }
    }
  }
}

