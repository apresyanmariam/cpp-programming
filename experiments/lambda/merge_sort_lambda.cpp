#include <iostream>
#include <vector>
using namespace std;

void merge(vector<int>& v, int left, int mid, int right, auto comp) {

    vector<int> temp;

    int i = left;
    int j = mid + 1;

    while (i <= mid && j <= right) {
        if (comp(v[i], v[j])) {
            temp.push_back(v[i++]);
        } else {
            temp.push_back(v[j++]);
        }
    }

    while (i <= mid)
        temp.push_back(v[i++]);

    while (j <= right)
        temp.push_back(v[j++]);

    for (int k = 0; k < temp.size(); k++)
        v[left + k] = temp[k];
}

void mergeSort(vector<int>& v, int left, int right, auto comp) {

    if (left >= right) return;

    int mid = left + (right - left) / 2;

    mergeSort(v, left, mid, comp);
    mergeSort(v, mid + 1, right, comp);

    merge(v, left, mid, right, comp);
}

int main() {
    vector<int> v = {8, 3, 4, 7, 2, 5, 6, 1};

    mergeSort(v, 0, v.size() - 1,
              [](int a, int b) {
                  return a > b; //descending order
              });

    for (int x : v) cout << x << " ";


    //1 3 5 7 2 4 6 8
    mergeSort(v, 0, v.size() - 1,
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