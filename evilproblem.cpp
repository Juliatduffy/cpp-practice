#include <iostream>
#include <vector>
using namespace std;

int main() {
    long n, p, k, repeats;
    long clock = 0, idx = 0, day = 0;
    cin >> n >> p >> k;

    vector<long> a(n);
    long total = 0;
    for(long i = 0; i < n; i++){
        cin >> a[i];
        total += a[i];
    }

    // given starting idx, we want to know how far to ending idx
    vector<long> chunks(n);
    long p1 = 0;
    long p2 = (p / total) * n;
    long sum = (p / total) * total;

    while(p1 < n){
        if(chunks[p1]) break;
        int next = a[p2 % n];
        if (sum + next > p){
            chunks[p1] = (p2 - p1);
            sum -= a[p1];
            p1++;
        }
        else {
            sum += next;
            p2++;
        }
    }

    struct c{
        long day;
        long idxOnDay;
    };

    vector<long> seenStartingStudents(n); 
    vector<c> startingStudentInfo(n);  


    long res = 0; 

    while(day < k){

        // get time for current student
        long curr = a[idx % n];

        // cache seen solutions
        if(clock == 0) {

            if(seenStartingStudents[idx % n] == curr) {
                c studentInfo = startingStudentInfo[idx % n];
                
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
        idx += chunks[idx % n];
        day++;
    }


    cout << idx / n;
}