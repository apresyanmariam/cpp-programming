#include <boost/type_index.hpp>
#include <iostream>

template <typename T>
void foo(T& t) {
    std::cout << boost::typeindex::type_id<T>().pretty_name() << '\n'; //gives T - int
    std::cout << boost::typeindex::type_id<decltype(t)>().pretty_name() << '\n';//gives type of t - int&
}


int main(){
    int x = 5;
    foo(x);
    //int
    //int&

    return 0;
}