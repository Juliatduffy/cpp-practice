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

    // path 1 = start corner - adj corner 1
    vector<int> path1;
    int curr = adj_corner1;
    path1.push_back(curr);
    while (parents[curr] != -1) {
        path1.push_back(parents[curr]);
        curr = parents[curr];
    }
    int mid1 = path1[path1.size() /2];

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
    // find shortest path between all corners, middle  of those paths will 
    // allow us to fins the middle point

    // we know which corners are adjacent bucause they will have shortest path, forthest away path will be opposite corner
    
    // then we can find the two midpoints, from eaither side of the grid, cut diagonally, like two midpoints of paths connected to starting corner
    // two midpoints not connected to starting corner and find the longer path between the nodes on each side starting from 
    // either of the top left nodes, then the middle of THAT path is the middle of the squre
    return 0;
}














