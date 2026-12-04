#include <iostream>
#include <type_traits>
#include <boost/type_index.hpp>

//std::remove_reference<T>::type can be replaced with std::remove_reference_t<T>
//short alias

template<typename T>
std::remove_reference_t<T>&& my_move(T&& t){
    return static_cast<std::remove_reference_t<T>&&>(t);
}

template<typename T> //lvalue
T&& my_forward(std::remove_reference_t<T>& t){
    return static_cast<T&&>(t);
}

template<typename T> //rvalue
T&& my_forward(std::remove_reference_t<T>&& t){
    return static_cast<T&&>(t);
}




template <typename T>
void foo(T&& t){
    std::cout << boost::typeindex::type_id_with_cvr<T>().pretty_name() << '\n';
    std::cout << boost::typeindex::type_id_with_cvr<decltype(t)>().pretty_name() << '\n';
}



int main(){
    int x = 5;
    foo(my_move(7));//already rvalue T=int, t=int&&
    foo(my_move(x));//becomes rvalue T=int, t=int&&

    auto&& a = x; //lvalue ref
    foo(a);


    int b = 10;

    my_forward<int&>(x); //first overload - int&
    my_forward<int>(x); //first overload int&&

    my_forward<int>(10); //second overload int&&

    return 0;
}