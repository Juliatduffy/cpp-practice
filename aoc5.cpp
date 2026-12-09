#include <iostream>
#include <sstream>
#include <algorithm>
#include <unordered_set>
#include <string>
using namespace std;

string oct(string str){
    int n = stoi(str), i = 0, octalNum[100];
    while (n > 0)
    {
        octalNum[i++] = n % 8;
        n /= 8;
    }
    string ans = "";
    for (int j = i - 1; j >= 0; j--) ans.push_back(octalNum[j] + '0');
    return ans == "" ? "0" : ans;
}

int main() {
    string t;
    long total=0;
    vector<string> input;
    unordered_set<string> seen_values;
    vector<vector<string>> tokens_list;
    while(cin >> t){
        input.push_back(t);    
    }

    // add all permutations to tokens list
    for(int i = 0; i < input.size(); i++){
        for(int j = 0; j < input.size(); j++){
            for(int k = 0; k < input.size(); k++){
                tokens_list.push_back({input[i], input[j], input[k]});
            }
        }

    }
    // try all permutations
    for(const auto& tokens : tokens_list){

        string value = "0";
        for(auto w : tokens){

            if(find(w.begin(), w.end(), '*') != w.end()){
                int num = stoi( value );
                num = num * (w[2] - '0');
                value = to_string(num);
            }

            else if(find(w.begin(), w.end(), '/') != w.end()){
                int num = stoi( value );
                num = num / (w[2] - '0');
                value = to_string(num);
            }

            else if(find(w.begin(), w.end(), '>') != w.end()){
                char a = w[1];
                char b = w[4];
                replace( value.begin(), value.end(), a, b);
            }

            else if(find(w.begin(), w.end(), 'b') != w.end()){
                if(value.size() == 1){
                    value = "0";
                }
                else {
                    value.pop_back();
                }
            }

            else if(find(w.begin(), w.end(), 'o') != w.end()){
                value = oct(value);
            }

            else {
                if(value == "0")
                    value = w[1];
                else
                    value += w[1];
            }
        }

        if(value != ""){
            if(seen_values.find(value) == seen_values.end()){
                total += stoi(value);
                seen_values.insert(value);
            }
        } 

        // for (size_t i = 0; i < tokens.size(); i++)
        // {
        //     cout << tokens[i];
        // }
        // cout << endl;

    }

    cout << total << endl;
    return 0;
}











int perform_op(int num, string op){
        if(find(op.begin(), op.end(), '*') != op.end()){
            return num * op[2] > 9999 ? num : num * op[2];
        }

        if(find(op.begin(), op.end(), '/') != op.end()){
            return num / op[2];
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
            string v = oct(value);
            if(v.size() < 5) value = v;
            return stoi(value);
        }
        
        string value = to_string(num);
        if(value == "0") value = op[1];
        else value += op[1];
        return stoi(value);
}











// vector<vector<string>> debug_list = {
//     {"[9]","[oct]","[bksp]"},
//     {"[9]","[/2]", "[/2]"},
//     {"[9]","[/2]"},
//     {"[9]","[oct]","[/2]"},
//     {"[9]","[*9]","[bksp]"},
//     {"[9]"},
//     {"[9]","[oct]"},
//     {"[9]","[oct]", "[oct]"},
//     {"[9]","[/2]", "[*9]"},
//     {"[9]","[*9]", "[/2]"},
//     {"[9]","[9]", "[/2]"},
//     {"[9]","[*9]"},
//     {"[9]","[*9]","[1->9]"},
//     {"[9]","[9]"},
//     {"[9]","[oct]","[9]" },
//     {"[9]","[*9]","[oct]"},
//     {"[9]","[9]","[oct]"},
//     {"[9]","[*9]","[*9]"},
//     {"[9]","[*9]","[9]"},
//     {"[9]","[9]","[*9]"},
//     {"[9]","[9]","[9]"}
// };

// for(const auto& w : debug_list){

//     if(find(tokens_list.begin(), tokens_list.end(), w) == tokens_list.end()){
//         for (size_t i = 0; i < w.size(); i++)
//         {
//             cout << w[i];
//         }
//         cout << endl;
//     }
// }