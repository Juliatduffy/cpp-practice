#include <iostream>
using namespace std;

vector<int> insertion_sort(vector<int> nums);

int main(int argc, char** args){
    
    vector<int> nums;
    for(int i = 1; i < argc; i++){
        nums.push_back(atoi(args[i]));
    }
    vector<int> sorted = insertion_sort(nums);
    for(auto n : sorted){
        cout << n << endl;
    }
    return 0;

}

vector<int> insertion_sort(vector<int> nums) {

    for(int i = 0; i < nums.size(); i++){
        int a = nums[i];
        int smallest = a;
        int smallestIdx = i;
        for(int j = i + 1; j < nums.size(); j++){
            int b = nums[j];
            if(b < smallest) {
                smallest = b;
                smallestIdx = j;
            }
        }
        nums[i] = smallest;
        nums[smallestIdx] = a;
    }
    return nums;
}

// 1 2 3 4 5

// 5 4 3 2 1 

// 1 4 3 2 5 

// 1 2 3 4 5