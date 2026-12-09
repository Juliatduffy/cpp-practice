#include <iostream>
#include <vector> 
#include <utility> 
#include <map>
#include <algorithm>
using namespace std;

struct Segment {
    int start_station;
    int arrival_station;
    int start_time;
    int arrival_time;
};

int main() {
    int num_stations, num_segments, start_station, arrival_station, start_time, arrival_time;
    cin >> num_stations >> num_segments;
    
    // read all segments
    vector<Segment> segments(num_segments);
    for(int i = 0; i < num_segments; i++){
        cin >> start_station >> arrival_station>> start_time >> arrival_time;
        segments[i] = {start_station, arrival_station, start_time, arrival_time};
    }
    
    // process all possible states (what station at what time)
    vector<vector<int>> times(num_stations);
    times[1] = {0};
    for(int i = 0; i < num_segments; i++){
        Segment s = segments[i];
        times[s.start_station].push_back(s.start_time);
        times[s.arrival_station].push_back(s.arrival_time);
    }

    // sort times in each list of times
    for(int i = 0; i < num_stations; i++){
        sort(times[i].begin(), times[i].end());
        times[i].erase(unique(times[i].begin(), times[i].end()), times[i].end());
    }

    // add edges between consecutive states at a given station
    map<pair<int, int>, vector<pair<pair<int, int>, int>>> graph;   
    for (int i = 1; i <= num_stations; i++){
        for (int j = 0; j + 1 < times[i].size(); j++){
            pair<int, int> from = {i, times[i][j]};
            pair<int, int> to = {i, times[i][j+1]};
            graph[from].push_back({to, times[i][j+1] - times[i][j]});
        }
    }

    // add trips between stations with a cost of 0
    for (int i = 0; i < num_segments; i++){
        pair<int, int> from = {segments[i].start_station, segments[i].start_time};
        pair<int, int> to = {segments[i].arrival_station, segments[i].arrival_time};
        graph[from].push_back({to, 0}); 
    }

    // Djikstras over the graph

    

}