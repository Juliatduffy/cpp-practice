#include <iostream>
#include <unordered_set>
#include <vector>

using namespace std;

class Solution {
    public:
        int removeDuplicates(vector<int>& nums) {
        // populate "seen"
        unordered_set<int> seen = unordered_set<int>();
        int p = 0, q = 0;
        while(p < (int)nums.size()){
                //cout << "size: " << nums.size() << endl;
                if(!seen.count(nums[p])){
                    seen.insert(nums[p]);
                }
                else {
                    q = p + 1;
                    while(q < (int)nums.size()){
                        if(!seen.count(nums[q])){
                            nums[p] = nums[q];
                        }
                        q++;
                    }
                    if(q == (int)nums.size()) break;
                }
                p++;
        }
        return p;
        }
    };
