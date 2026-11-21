#include <iostream>
#include <cstring>
#include "string.h"


int main(){
    // My_String s("abs");
    // My_String s2("123456789012345");

    // s = s2;
    // std::cout<<s.data()<<"\n";
    // s.push_back('6'); //sso mode 0 cow mode 0
    // std::cout<<s.is_COW()<<" "<<s.is_SSO()<<"\n";
    // s = s2; // s is in heap mode becomes sso mode, s2 is in sso mode
    // std::cout<<s.is_COW()<<" "<<s.is_SSO()<<"\n";

    My_String str1("1234567890123456");
    My_String str2("12345678901234567");

    str1 = str2;
    std::cout<<str1.is_COW()<<" "<<str1.is_SSO()<<"\n"; //both are in cow mode 1 0
    std::cout<<str2.is_COW()<<" "<<str2.is_SSO()<<"\n"; //1 0

    //when doing push back 0 0 for that str
    str1.push_back('0');
    std::cout<<str1.is_COW()<<" "<<str1.is_SSO()<<"\n"; // 0 0

    return 0;
}