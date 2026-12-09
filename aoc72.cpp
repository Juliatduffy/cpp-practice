#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <z3++.h>
#include <unordered_set>
using namespace std;

int main() {
   
   #define GRID_SIZE 30
    string str, word;
    queue<vector<string>> q;
    z3::context ctx;
    z3::optimize s(ctx);
    unordered_map<string, pair<z3::expr, z3::expr>> grid;

    // read input, save exact coordinates into grid
    while(getline(cin, str)){
        if (str.empty()) break;
        bool exact_coordinate = false, between = false, relative = false;
        stringstream ss(str);
            vector<string> instr;
            while (ss >> word) {
                instr.push_back(word);
                if(word == "at"){
                    exact_coordinate = true;
                }
                if(word == "between"){
                    between = true;
                }
                if(word == "from"){
                    relative = true;
                }
            }
            if(exact_coordinate) {
                std::vector<std::string> vector;
                std::stringstream ss(instr[3]);
                std::string item;
                while (std::getline(ss, item, ',')) vector.push_back(item);
                int x_val = stoi(vector[0]);
                int y_val = stoi(vector[1]);
                string p = instr[0];

                auto [px, py] = grid.emplace(
                    p, make_pair(ctx.int_const((p + "_x").c_str()), ctx.int_const((p + "_y").c_str()))
                ).first->second;
                s.add(px == x_val, 1);
                s.add(py == y_val, 1);
            }

            else if(between){
                string a = instr[3];
                string b = instr[5];
                string p = instr[0];

              auto [px, py] = grid.emplace(
                p,
                make_pair(ctx.int_const((p + "_x").c_str()), ctx.int_const((p + "_y").c_str()))
                ).first->second;

                auto [ax, ay] = grid.emplace(
                    a,
                    make_pair(ctx.int_const((a + "_x").c_str()), ctx.int_const((a + "_y").c_str()))
                ).first->second;

                auto [bx, by] = grid.emplace(
                    b,
                    make_pair(ctx.int_const((b + "_x").c_str()), ctx.int_const((b + "_y").c_str()))
                ).first->second;

                s.add(2 * px == ax + bx, 1);
                s.add(2 * py == ay + by, 1);
            }

            else if(relative){

                std::vector<std::string> vector;
                std::stringstream ss(instr[2]);
                std::string item;
                while (std::getline(ss, item, ',')) vector.push_back(item);
                int x_adj = stoi(vector[0].substr(1));
                int y_adj = stoi(vector[1].substr(1));

                string p = instr[0];
                string a = instr[4];

                auto [px, py] = grid.emplace(
                    p,
                    make_pair(ctx.int_const((p + "_x").c_str()), ctx.int_const((p + "_y").c_str()))
                ).first->second;

                auto [ax, ay] = grid.emplace(
                    a,
                    make_pair(ctx.int_const((a + "_x").c_str()), ctx.int_const((a + "_y").c_str()))
                ).first->second;

                if (vector[0][0] == '+') {
                    s.add(px == ax + x_adj, 1);
                } else {
                    s.add(px == ax - x_adj, 1);
                }

                if (vector[1][0] == '+') {
                    s.add(py == ay + y_adj, 1);
                } else {
                    s.add(py == ay - y_adj, 1);
                }
            }
        }
    
    if (s.check() == z3::sat) {
        z3::model m = s.get_model();
        auto [tx, ty] = grid.at("X"); 
        cout << m.eval(tx) << "," << m.eval(ty) << endl;
    } 
    else {
        cout << "oops" << endl;
    }
}