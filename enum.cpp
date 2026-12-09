#include <iostream>
using namespace std;

int main() {
    /**
     * Notes: printing an enum results in its index, ex cout << Thursday << endl; prints 3.
     */

    enum day {Monday, Tuesday, Wednesday, Thursday, Friday, Saturday, Sunday};
    string days[7] = {"Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"};

   
    day my_fav_day_of_the_week = Thursday;

    if(my_fav_day_of_the_week == Monday){
        cout << "I'm lying'!" << endl;
    }
    else cout << "My favorite day is: " << days[my_fav_day_of_the_week] << endl;

    return 0;
}
