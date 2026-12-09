#include <iostream>
#include <sstream>
#include <sstream>
#include <algorithm>
#include <unordered_set>
#include <string>
#include <vector>
using namespace std;

/*
7-8
6-9,8
1-4,6
5-7,6,2
9-2,4
3-1
8-3
*/

void rotateMatrix(vector<vector<int>>& mat) {
    int n = mat.size();
    vector<vector<int>> res(n, vector<int>(n));
      for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            res[n - j - 1][i] = mat[i][j];
        }
    }
    mat = res;
}

void flipHorizontally(vector<vector<int>>& mat) {
    int n = mat.size();
    vector<vector<int>> res(n, vector<int>(n));
      for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            res[i][mat.size()-1 -j] = mat[i][j];
        }
    }
    mat = res;
}

void bfs(unordered_map<int, vector<int>> graph, int start, vector<int> &parents, vector<int> &dist) {
    queue<int> q;                     
    unordered_set<int> seen;  
    q.push(start);
    dist[start] =0;
    while (!q.empty()) {
        int a = q.front();
        q.pop();
        
        for(int neighbor : graph[a]){
            if(dist[neighbor] == 1e9){
                parents[neighbor] = a;

                q.push(neighbor);

                dist[neighbor] = dist[a]+1;
            }
        }
    }
}



int main() {
    string e;
    unordered_map<int, vector<int>> graph;
    vector<int> corners;
    while(cin >> e)  {
        replace(e.begin(), e.end(), '-', ',');
        vector<string> parts;
        stringstream ss(e);
        string item;
        while (getline(ss, item, ',')) parts.push_back(item);

        for(int i = 1; i < parts.size(); i++){
            int u = stoi(parts[0]);
            int v = stoi(parts[i]);
            graph[u].push_back(v);    
            graph[v].push_back(u);   
        }
    }
    for(int i = 0; i < graph.size(); i++){
        if(graph[i].size() == 2){
            corners.push_back(i);
        }
    }

    vector<int> parents(graph.size(), -1);
    vector<int> dist(graph.size(), 1e9);
    bfs(graph, corners[0], parents, dist);

    int start_corner = corners[0];
    int max_dist = 0;
    int opposite_corner;
    for(int i = 0; i < dist.size(); i++){
        if(dist[i] > max_dist && dist[i] != 1e9) {
            max_dist = dist[i];
            opposite_corner = i;
        }
    }
    int adj_corner1 = -1, adj_corner2 = -1;

    for(int i = 0; i < 4; i++){
        int corner = corners[i];
        if(corner != start_corner && corner != opposite_corner){
            if(adj_corner1 == -1) adj_corner1 = corner;
            else adj_corner2 = corner;
        }
    }

    unordered_set<int> seen;
    vector<vector<int>> grid;
    grid.push_back({});

    // path 1 = start corner - adj corner 1
    vector<int> path;
    int curr = adj_corner1;
    path.push_back(curr);
    while (parents[curr] != -1) {       
        path.push_back(parents[curr]);
        curr = parents[curr];
    }

    for(int i = 0; i < path.size(); i++){
        grid[0].push_back(path[i]);
        seen.insert(path[i]);
    }
    
    for(int i = 0; i < path.size()-1; i++){
        grid.push_back({});
        for(int j = 0; j < path.size(); j++){
            vector<int> neighbors = graph[grid[i][j]];
            for(int neighbor : neighbors){
                if(find(seen.begin(), seen.end(), neighbor) == seen.end()){
                    grid[i+1].push_back(neighbor);
                    seen.insert(neighbor);
                }
            }
        }
    }

    rotateMatrix(grid);
    flipHorizontally(grid);

    // for(int i = 0; i < grid.size(); i++){
    //     for( int j = 0; j < grid.size(); j++){
    //         int e = grid[i][j];
    //         if(e == 1 || e == 2 || e == 3){
    //             cout << "id: " << e<< " x: " << i << " y: " << j << endl;
    //         }
    //     }
    // }


    for(int i = 0; i < grid.size(); i++){
        for( int j = 0; j < grid.size(); j++){
            int e = grid[i][j];
            if(e == 2026){
                cout << "id: " << e<< " x: " << i << " y: " << j << endl;
                cout << "transformed coordinates: " << i +20 << "," << j+26 << endl;
            }
        }
    }

    /*
        flip 
        id: 1 x: 27 y: 4
        id: 2 x: 9 y: 33
        id: 3 x: 36 y: 9

        no flip 
        id: 1 x: 27 y: 36
        id: 2 x: 9  y: 7
        id: 3 x: 36 y: 31

    */

    // // debug
    // for(int i = 0; i < grid.size(); i++){
    //     cout << grid[i][0] << grid[i][1] << grid[i][2]<< endl;
    // }

    // rotate until all x are correct

    // transpose if y is not correct 





   
    return 0;
}



/*  
    // path 2 = opposite corner - adj corner 2
    fill(parents.begin(), parents.end(), -1);
    fill(dist.begin(), dist.end(), 1e9);
    bfs(graph, opposite_corner, parents, dist);

    vector<int> path2;
    curr = adj_corner2;
    path2.push_back(curr);
    while (parents[curr] != -1) {
        path2.push_back(parents[curr]);
        curr = parents[curr];
    }
    int mid2 = path2[path2.size() /2];

    // find middle element of both, bfs between, find middle of that
    // path 2 = opposite corner, corners[1]
    fill(parents.begin(), parents.end(), -1);
    fill(dist.begin(), dist.end(), 1e9);
    bfs(graph, mid1, parents, dist);

    vector<int> path3;
    curr = mid2;
    path3.push_back(curr);
    while (parents[curr] != -1) {
        path3.push_back(parents[curr]);
        curr = parents[curr];
    }
    int middle_element = path3[path3.size()/2];

    cout << middle_element << endl;
 */










