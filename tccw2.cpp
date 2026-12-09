#include <iostream>
#include <stack>
using namespace std;
using std::string;
using std::cin;
using std::cout;

int main() {
  int n;
  char top;
  string str;
  int paren = 0, angle = 0, curly = 0;
  cin >> n;
  cin >> str;  
  bool valid = true;
  stack<char> recent;
  for(int i = 0; i < n; i++){
    switch(str[i]) {
      case('['):
        angle++;
        recent.push('[');
        break;
      case(']'):
        angle--;
        top = recent.top();
        if(angle<0 || recent.empty() || recent.top() != '[') valid = false;
        if(!recent.empty()) recent.pop();
        break;
      case('{'):
        curly++;
        recent.push('{');
        break;
      case('}'):
        curly--;
        if(curly<0 || recent.empty() || recent.top() != '{') valid = false;
        if(!recent.empty()) recent.pop();
        break;
      case('('):
        paren++;
        recent.push('(');
        break;
      case(')'):
        paren--;
        if(paren<0 || recent.empty() || recent.top() != '(') valid = false;
        if(!recent.empty()) recent.pop();
    }
  } 
  if(valid && paren == 0 && angle == 0 && curly == 0) cout << "Valid";
  else cout << "Invalid";
}