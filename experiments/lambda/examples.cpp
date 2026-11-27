#include <iostream>
using namespace std;

class MyClass {
    int x = 10;

public:
    void foo() {
        auto f = [this]() {
            cout << x; //can access x by [this]
        };

        f();
    }
};



int main() {
    int x = 10;

    auto f1 = [x]() {
        cout << x;
    };

    f1(); // 10


    int y = 5;

    auto f2 = [] {
        cout << y;
    };

    f2(); //error cant access local vars



    auto f3 = [x]() {
        // x = 20; //error cant modify its copy
        cout << x;
    };

    f3();



    auto f4 = [&x]() {
        x = 20; //can modify by ref
    };

    f4();



    return 0;
}