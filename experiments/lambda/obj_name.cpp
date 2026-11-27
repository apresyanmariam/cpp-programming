//g++ -c obj_name.cpp -o main.o
//inspecting symbols ---- nm -C main.o

//main::{lambda(int, int)#1}::operator()(int, int) cons

int main() {
    auto f = [](int a, int b) {
        return a + b;
    };

    f(2, 3);

    return 0;
}