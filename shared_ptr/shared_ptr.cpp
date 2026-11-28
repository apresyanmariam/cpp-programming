#include <iostream>

template <typename T>

class SharedPtr {
private:
    T* ptr;
    int* count;

public:
    SharedPtr(T* p = nullptr){
        ptr = p;
        count = new int(1);
    }

    SharedPtr(const SharedPtr& other){
        ptr = other.ptr;
        count = other.count;
        ++(*count);
    }

    ~SharedPtr() {
        if (count == nullptr) return;

        --(*count);

        if (*count == 0){
            delete ptr;
            delete count;
        }
    }

    int use_count() const{
        if (count == nullptr) return 0;

        return *count;
    }

    void reset(){
        --(*count);

        if (*count == 0) {
            delete ptr;
            delete count;
        }

        ptr = nullptr;
        count = nullptr;
    }
};

int main() {
    SharedPtr<int> p1(new int(10));

    SharedPtr<int> p2 = p1;

    SharedPtr<int> p3 = p1;

    std::cout << p1.use_count() << '\n'; //3
    p1.reset();
    std::cout << p1.use_count() << '\n'; //after reseting 0

    std::cout << p2.use_count() << '\n'; //2 beacuse p1 is no longer sharedptr 


    {
    SharedPtr<int> p4 = p2;
    SharedPtr<int> p5 = p2;
    std::cout << p2.use_count() << '\n'; //4
    }

    std::cout << p2.use_count() << '\n'; //still 2 because destr are called for p4, p5


    return 0;
}
