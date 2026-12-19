#include <iostream>
#include <thread>
#include <future>
#include <utility>

int sum(int a, int b){
    return a + b;
}

std::future<int> myAsync(int (*foo)(int, int), int a, int b){
    std::packaged_task<int(int, int)> task(foo); //value or exception
    std::future<int> f = task.get_future();

    std::thread t(std::move(task), a, b);
    t.detach();

    return f;
}

int main(){
    auto result = myAsync(sum, 5, 10);

    std::cout << result.get();
}