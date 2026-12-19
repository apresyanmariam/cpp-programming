#include <atomic>
#include <iostream>
#include <thread>

//writing with simple true false flags wont work because thread would still race before bool changes,
//  so we need to use atomic bool to avoid race conditions.

class SpinLock{
private:
    std::atomic<bool> locked{false};

public:
    void lock(){
        while (locked.exchange(true)){}
    }

    void unlock(){
        locked.store(false);
    }
};


SpinLock spin;
int counter = 0;

void increment(){
    spin.lock();
    ++counter;
    spin.unlock();
}


int main(){
    std::thread t1(increment);
    std::thread t2(increment);

    t1.join();
    t2.join();
    std::cout << "Counter: " << counter << std::endl;
    return 0;
}