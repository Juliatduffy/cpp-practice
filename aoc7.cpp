#include <iostream>
#include <string>
#include <sstream>
#include <unordered_set>
using namespace std;

int main() {
    /*
    A is at 10606,13707
    B is +17,-161 from A
    C is -91,+60 from D
    E is at 10379,13888
    G is +0,-0 from H
    SHOVEL is between F and C
    F is at 9960,13817
    D is between E and B
    */
   string s;
   unordered_map<string, pair<int, int>> grid;
   string word;
   queue<vector<string>> q;
   bool exact_coordinate = false;

   while(getline(cin, s)){
       stringstream ss(s);
        vector<string> instr;
        while (ss >> word) {
            instr.push_back(word);
            if(word == "at"){
                exact_coordinate = true;
            }
            
        }
        if(exact_coordinate) {
            std::vector<std::string> vector;
            std::stringstream ss(instr[3]);
            std::string item;
            while (std::getline(ss, item, ',')) {
                vector.push_back(item);
            }
            grid[instr[0]] = {stoi(vector[0]),stoi(vector[1])};
        }
        else q.push(instr);

        exact_coordinate = false;
    }

    while(q.size() > 0){
        vector<string> curr = q.front();
        q.pop();
        if(curr[3] == "from"){
            if(grid.find(curr[4]) != grid.end()){
                pair<int, int> coords = grid[curr[4]];
                std::vector<std::string> vector;
                std::stringstream ss(curr[2]);
                std::string item;
                while (std::getline(ss, item, ',')) {
                    vector.push_back(item);
                }
                
                if(vector[0][0] == '+') coords.first += stoi(vector[0].substr(1));
                else coords.first -= stoi(vector[0].substr(1));

                if(vector[1][0] == '+') coords.second += stoi(vector[1].substr(1));
                else coords.second -= stoi(vector[1].substr(1));
                grid[curr[0]] = coords;
            }
            else if(grid.find(curr[0]) != grid.end()){
                pair<int, int> coords = grid[curr[4]];
                std::vector<std::string> vector;
                std::stringstream ss(curr[2]);
                std::string item;
                while (std::getline(ss, item, ',')) {
                    vector.push_back(item);
                }
                
                if(vector[0][0] == '+') coords.first -= stoi(vector[0].substr(1));
                else coords.first += stoi(vector[0].substr(1));

                if(vector[1][0] == '+') coords.second -= stoi(vector[1].substr(1));
                else coords.second += stoi(vector[1].substr(1));
                grid[curr[4]] = coords;
            }
            else q.push(curr);
        }
        else if(curr[2] == "between"){
            if(grid.find(curr[3]) != grid.end() && grid.find(curr[5]) != grid.end()){
                grid[curr[0]] = make_pair((grid[curr[3]].first + grid[curr[5]].first)/ 2, (grid[curr[3]].second + grid[curr[5]].second)/ 2);
                if(curr[0] == "SHOVEL") 
                    break;
            }
            else if(grid.find(curr[0]) != grid.end() && grid.find(curr[5]) != grid.end()){
                grid[curr[3]].first  = grid[curr[0]].first - (grid[curr[5]].first - grid[curr[0]].first);
                grid[curr[3]].second  = grid[curr[0]].second - (grid[curr[5]].second - grid[curr[0]].second);
            }
            else if(grid.find(curr[0]) != grid.end() && grid.find(curr[3]) != grid.end()){
                grid[curr[5]].first  = grid[curr[0]].first + (grid[curr[0]].first - grid[curr[3]].first);
                grid[curr[5]].second  = grid[curr[0]].second + (grid[curr[0]].second - grid[curr[3]].second);
            }
            else q.push(curr);
            
        }

        /*
        Idea: build a queue, if the line tells you exact coordinates, add it to graph / coordinates set
        while queue not empty and SHOVEL not found, loop through queue items adding them to graph if their
        position is relation
        */
    }
    cout << grid["SHOVEL"].first << "," <<  grid["SHOVEL"].second << endl;
}