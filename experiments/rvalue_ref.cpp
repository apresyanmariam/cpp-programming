#include <boost/type_index.hpp>
#include <iostream>



template <typename T>
void foo(T&& t) {
    std::cout << boost::typeindex::type_id_with_cvr<T>().pretty_name() << '\n';
    std::cout << boost::typeindex::type_id_with_cvr<decltype(t)>().pretty_name() << '\n';
}


// int& ref(){
//     int a = 3;
//     return a; //dangling ref
// }

int a = 7;

int& ref(){
    return a; //lvalue reference
}


int main(){
    ref() = 5;
    int& b = ref(); //lvalue
    std::cout<<b; //5
    a = 7;
    std::cout<<b<<"\n"; //7 refering to the same address a and b 


    //If initialized with an lvalue → auto deduces int&.
    //If initialized with an rvalue → auto deduces int.

    auto&& r = 5; //rvalue int&&
    auto&& rr = r; //becomes lvalue int& && same as int&

    
    int l = 4;
    auto&& r1 = l; //lvalue int& && same as int&
    auto&& r2 = r1; //lvalue int& && same as int&


    //in this case T becomes int&, t is lvalue ref so int&
    int f = 5;
    foo(f);

    //in this case T is int, t is an rvalue ref so int&&
    foo(5);

    //f becomes rvalue so T is int and t is int&&
    foo(std::move(f));
    

}