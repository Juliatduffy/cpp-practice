#include <iostream>
#include <unordered_set>
using namespace std;

#define M 141
#define N 141

vector<vector<int>> grid(M);


int main(){
    string program;
    int res = 0;

    for(int i = 0; i < M; i++){
        cin >> program;
        for(int j = 0; j < N; j++){
            if(program[j] == '#') grid[i].push_back(j);
        }
    }

    // for each row
    for(int i = 0; i < M; i++){
            // for each hashtag
            for (int j = 0; j < grid[i].size(); j++) {
                int topleft =  grid[i][j];
                // check each row starting with this row
                for (int k = i; k < M; k++) {
                    // check each hashtag
                    for (int l = 0; l < grid[k].size(); l++){
                        // make sure it is right of this hashtag and not the same hastag (k and i are the same and l and j)
                        if(grid[k][l] >= topleft && (k != i || grid[i][l] != grid[k][l])){
                            int topright = grid[k][l];
                            // check manhattan ditance;
                            int xdiff = topright - topleft;
                            int ydiff = k - i;
                            if(k + xdiff < M && topleft - ydiff >= 0){
                                if (find(grid[k + xdiff].begin(), grid[k + xdiff].end(), topright-ydiff) != grid[k + xdiff].end()
                                    && find(grid[i + xdiff].begin(), grid[i + xdiff].end(), topleft-ydiff) != grid[i + xdiff].end()){
                                        res++;
                                }
                            }
                        }
                    }
                }
            }
    }
    cout << res << endl;
    
}