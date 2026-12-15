#include <iostream>
#include <concepts> //std::same_as
#include <type_traits>

// //gives error, not used
// template<typename T>
// struct is_int{};

// template<>
// struct is_int<int>{
//     using type = int;
// };

// template<typename T>
// T foo(is_int<T>::type a){
//     return a;
// }


//without error solution

template<typename T>
void foo(T a){}

template<typename T>
requires std::same_as<T, int>
void foo(T a) {
    std::cout << "int overload" << "\n";
}

//can be any integral type
// template<std::integral T>
// T foo(T a){
//     return a;
// }


template<typename T>
void show(T value){
    if constexpr (std::is_integral_v<T>){
        std::cout << value << '\n'; //skips if not integral type 
    } else {
        std::cout << value << '\n';
    }
}


int main() {
    foo(5);    // int overload: 5
    foo(5.5);  // no error

    show(5);    //prints 1
    show(5.5);  //prints 5.5
}