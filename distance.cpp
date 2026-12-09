#include <iostream>
#include <cmath>
#include <vector>
#include <utility>
#include <iomanip>
#include <algorithm>
using namespace std;
using std::cin;
using std::cout;

/*
Graham's scan Algorithm
- The algorithm first finds the bottom-left-most point. o(n)

- Next, all the other points are sorted by polar angle in 
  clockwise order, break ties by distance.

- Then we iterate through each point one by one, and make sure 
  that the current point and the two before it make a clockwise 
  turn, otherwise the previous point is discarded, since it would 
  make a non-convex shape. Checking for clockwise or anticlockwise 
  nature can be done by checking the orientation.

- We use a stack to store the points, and once we reach the original 
  point $P_0$ , the algorithm is done and we return the stack 
  containing all the points of the convex hull in clockwise order.

- If you need to include the collinear points while doing a Graham scan, 
  you need another step after sorting. You need to get the last group of 
  the sorted vector, that is the points collinear with  $P_0$  and the 
  final point. The points on this ray should be reversed so that we can 
  output all the collinear points, otherwise the algorithm would get the 
  nearest point in this line and bail. This step shouldn't be included in 
  the non-collinear version of the algorithm, otherwise you wouldn't get 
  the smallest convex hull.
*/

pair<int,int> start;
vector<pair<int,int>> convex_hull;

double distance(pair<int,int> a, pair<int,int> b){
    return sqrt((a.first-b.first)*(a.first-b.first) + (a.second-b.second)*(a.second-b.second));
}

// check if slope is negative, positive, or infinity
int getGroup(int dx){
    if(dx == 0) return 0;
    if(dx < 0) return -1;
    else return 1;
}

bool polarSortComparator(pair<int,int> a, pair<int,int> b)
{
    if(a == b) return true;
    if(a == start) return true;
    if(b == start) return false;

    double dxA = a.first - start.first;
    double dyA = a.second - start.second;
    double dxB = b.first - start.first;
    double dyB = b.second - start.second;

    int groupA = getGroup(dxA); 
    int groupB = getGroup(dxB);
    if(groupA != groupB) return groupA < groupB;
    
    // if both slopes are infinity sort by y coordinate
    if(groupA == 0) return a.second < b.second;

    double slopeA = dyA / dxA;
    double slopeB = dyB / dxB;

    if(slopeA != slopeB) return(slopeA > slopeB);
    return distance(start, a) < distance(start, b);
}
double area(int a, int b, int c){
    int x1 = convex_hull[a].first;
    int x2 = convex_hull[b].first;
    int x3 = convex_hull[c].first;
    int y1 = convex_hull[a].second;
    int y2 = convex_hull[b].second;
    int y3 = convex_hull[c].second;
    return 0.5 * abs(x1 * (y2 - y3) + x2 * (y3 - y1) + x3 * (y1 - y2));
}

double determinant(pair<int,int> a, pair<int,int> b, pair<int,int> c){
    return (b.first - a.first) * (c.second-b.second) - (c.first - b.first) * (b.second - a.second);
 }

int main() {

    int n;
    cin >> n;
    vector<pair<int,int>> coordinates;
    double max_distance = 0.0;
    pair<int,int> lowest = {10000, 10000};

    
    // 1. read input, find bottom left-most point
    for(int i = 0; i < n; i++){
        int x, y;
        cin >> x >> y;
        coordinates.push_back({x,y});
        
        if(y <= lowest.second) {
            if(y == lowest.second){
                if(x < lowest.first){
                    lowest = {x,y};
                }
                
            }
            else lowest = {x,y};
        }
        start = lowest;
    }

    // 1.5. If there are only 2 points return answer directly
    if(n == 2) {
        cout << setprecision(15) << distance(coordinates[0], coordinates[1]);
        return 0;
    }

    // 2. sort points by polar angle using slope
    sort(coordinates.begin(), coordinates.end(), polarSortComparator);
    
    // 3. find points for convex hull
    vector<int> indicies;
    for(int i = 0; i < n; i++){
        //skip dups
        if (!indicies.empty() && coordinates[indicies.back()] == coordinates[i]) continue;
        // while there is concave angle remove mid
        while(indicies.size() >= 2 && determinant(coordinates[indicies[indicies.size()-2]], coordinates[indicies[indicies.size()-1]], coordinates[i]) >= 0){
            indicies.pop_back();
        }
        indicies.push_back(i);
    }

    // 4. build convex hull
    for(int i = 0; i < indicies.size(); i++){
        convex_hull.push_back(coordinates[indicies[i]]);
    }


    // 5. rotating caliper finally omg
    int s = convex_hull.size();
    if (s <= 1) {
        cout << setprecision(15) << 0.0;
        return 0;
    }
    if (s == 2) { 
        cout << setprecision(15) << distance(convex_hull[0], convex_hull[1]); 
        return 0; 
    }

    int j = 1;
    for (int i = 0; i < s; i++) {
        while (area(i, (i + 1) % s, (j + 1) % s) > area(i, (i + 1) % s, j)) {
            j = (j + 1) % s;
        }
        max_distance = std::max(max_distance, distance(convex_hull[i], convex_hull[j]));
        max_distance = std::max(max_distance, distance(convex_hull[(i + 1) % s], convex_hull[j]));
    }
    cout << setprecision(15) << max_distance;

}