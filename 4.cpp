#include <iostream>
using namespace std;
using std::cin;
using std::cout;
using std::endl;
using std::flush;


int main() {
  int n;
  cin >> n;
  char expected, ans = 'F';
  
  for(int i = 0; i < n; i++){
    cout << ans << endl;
    cin >> expected;
    if(!expected) break;
    if(ans == expected) {
      ans = ans == 'F' ? 'T' : 'F';
    }
  }
}

