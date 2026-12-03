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

    SharedPtr(SharedPtr&& other){
        ptr = other.ptr;
        count = other.count;
        other.ptr = nullptr;
        other.count = nullptr;
    }

    SharedPtr& operator=(const SharedPtr& other){
        if (this == &other) return *this;
        reset();
        
        ptr = other.ptr;
        count = other.count;

        if (count != nullptr)
            ++(*count);

        return *this;
    }

    SharedPtr& operator=(SharedPtr&& other){
        if (this == &other) return *this;

        reset();
        ptr = other.ptr;
        count = other.count;

        other.ptr = nullptr;
        other.count = nullptr;

        return *this;
    }

    ~SharedPtr() {
        if (count == nullptr) return;

        --(*count);

        if (*count == 0){
            delete ptr;
            delete count;
        }
    }

    T& operator*() const{
        return *ptr;
    }

    int use_count() const{
        if (count == nullptr) return 0;

        return *count;
    }

    void reset(){
        if (count == nullptr) return;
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

    
    SharedPtr<int> p6(new int(10));
    SharedPtr<int> p7(std::move(p6));
    SharedPtr<int> p8(new int(15));
    
    std::cout << *p7<< '\n'; //10

    p8 = std::move(p7);
    std::cout << *p8<< '\n'; //10



    return 0;
}
