#include <iostream>
#include <vector>
using namespace std;

int main() {
    long n, p, k, repeats;
    long clock=0, idx = 0, day = 0;
    cin >> n >> p >> k;

    vector<long> a(n);
    for(long i = 0; i < n; i++){
        cin >> a[i];
    }

    struct s{
        long day;
        long idxOnDay;
    };

    vector<int> seenStartingStudents(n); 
    vector<s> startingStudentInfo(n);  

    while(day < k){

        // get time for current student
        long curr = a[idx % n];

        // cache seen solutions
        if(clock == 0) {

            if(seenStartingStudents[idx % n] == curr) {
                s studentInfo = startingStudentInfo[idx % n];
                
                repeats = (k - day)/ (day - studentInfo.day);
                idx += (idx - studentInfo.idxOnDay) * repeats;
                day += (day - studentInfo.day) * repeats;
                clock = 0;

                if (day >= k) break;
            }
            else {
                seenStartingStudents[idx % n] = curr;
                startingStudentInfo[idx % n] = {day,idx};
            }

        }

        // move to next day
        if(clock + curr > p) {
            clock = 0;          
            day++;
        }
        else if(clock + curr == p) {
            idx++;              // idx keeps track of total student performances
            clock = 0;          // clock is today's clock, reset that ho 
            day++;
        }
        // stay on same day
        else {
            clock += curr;      
            idx++;          
        }
    }


    cout << idx / n;
}