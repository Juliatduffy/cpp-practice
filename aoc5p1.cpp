#include <iostream>
#include <sstream>
#include <algorithm>
#include <unordered_set>
#include <string>
using namespace std;

string oct(string str){
    vector<int> octNum;
    int n = stoi(str), i = 0;
    while (n > 0) { 
        octNum.push_back(n % 8);  
        n /= 8; 
        i++;
    }
    string ans = "";
    for (int j = i-1; j >= 0; j--) 
        ans.push_back(octNum[j] + '0');
    return ans == "" ? "0" : ans;
}

int perform_op(int num, string op){
        if(find(op.begin(), op.end(), '*') != op.end()){
            return num * (op[2] - '0');
        }

        if(find(op.begin(), op.end(), '/') != op.end()){
            return num / (op[2]- '0');
        }

        if(find(op.begin(), op.end(), '>') != op.end()){
            string value = to_string(num);
            char a = op[1];
            char b = op[4];
            replace(value.begin(), value.end(), a, b);
            return stoi(value);
        }

        if(find(op.begin(), op.end(), 'b') != op.end()){
            string value = to_string(num);
            if(value.size() == 1) value = "0";
            else value.pop_back();
            return stoi(value);
        }

        if(find(op.begin(), op.end(), 'o') != op.end()){
            string value = to_string(num);
            return stoi(oct(value));
        }
        
        string value = to_string(num);
        if(value == "0") value = op[1];
        else value += op[1];
        return stoi(value);
}

int bfs(vector<string> tokens_list) {
        int total = 0;
        queue<int> q;                     
        unordered_set<int> seen;  
        q.push(0);

        while (!q.empty()) {
            int a = q.front();
            q.pop();

            // Skip if already visited or seen
            if (a > 9999) continue;
            if(seen.find(a) !=  seen.end()) {
                continue;
            }
            else {
                total += a;
                seen.insert(a);
            }
            
            // Push all possible states that can be reached
            for(int i = 0; i < tokens_list.size(); i++){
                int res = perform_op(a, tokens_list[i]);
                if(seen.find(res) ==  seen.end()) q.push(res);
            }
        }
        return total;
    }



int main() {
    string t;
    vector<string> tokens_list;
    while(cin >> t)  tokens_list.push_back(t);    
    int total = bfs(tokens_list);
    cout << total << endl;
    return 0;
}














