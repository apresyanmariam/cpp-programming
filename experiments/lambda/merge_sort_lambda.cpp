#include <iostream>
#include <vector>
using namespace std;

void merge(auto left, auto mid, auto right, auto comp) {

    vector<int> temp;

    auto i = left;
    auto j = mid;

    while (i != mid && j != right) {
        if (comp(*i, *j)) {
            temp.push_back(*i++);
        } else {
            temp.push_back(*j++);
        }
    }

    while (i != mid)
        temp.push_back(*i++);

    while (j != right)
        temp.push_back(*j++);

    auto t = temp.begin();
    for (auto it = left; it != right; ++it){
        *it = *t;
        ++t;
    }
}

void mergeSort(auto left, auto right, auto comp) {

    if (left == right || left + 1 == right) return;

    auto mid = left + (right - left) / 2;

    mergeSort(left, mid, comp);
    mergeSort(mid, right, comp);

    merge(left, mid, right, comp);
}

int main() {
    vector<int> v = {8, 3, 4, 7, 2, 5, 6, 1};
    int count = 0;
    mergeSort(v.begin(), v.end(),
              [&count](int a, int b) {
                count++;
                return a > b; //descending order
              });
    cout << count;
            
    for (int x : v) cout << x << " ";


    //1 3 5 7 2 4 6 8
    mergeSort(v.begin(), v.end(),
        [](int a, int b) {
            if (a % 2 != b % 2) return a % 2 != 0; //odds first
            return a < b; //if both odd or even ascending order
        });


    //1 3 5 7 8 6 4 2
    [](int a, int b) {
        if (a % 2 != b % 2) return a % 2 != 0;// odds first

        if (a % 2 != 0) return a < b; // odds ascending

        return a > b; // evens descending
    };

    //5 -3 0 8 -1 4 -7 0 2
    //-7 -3 -1 8 5 4 2 0 0
    [](int a, int b) {
        if (a == 0 && b == 0) return false;

        if (a == 0) return false; // zero last

        if (b == 0) return true;  // before zero

        if (a < 0 && b < 0)
            return a < b;         // neg ascending

        if (a < 0)
            return true;          // neg befor pos

        if (b < 0)
            return false;         // pos after neg

        return a > b;             // pos descending
    };



    return 0;



}