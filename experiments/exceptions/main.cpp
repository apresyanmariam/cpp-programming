#include <iostream>
#include "exception.h"

class A{
public:
    ~A(){
        std::cout<<"destructor\n";
    }
};

void divide(int a, int b){
    A c; // first calls this objects destructor
    if(b == 0) throw myException("zero division\n");
    std::cout<<a/b;
}

int main(){
try{
    A b; // last calls this destructor
    try{
        A a; // second calls this objects destructor
        divide(2, 0);
    }
    catch(myException& e){
        std::cout<< e.what(); //third prints this
        //delete &e; //double free or corruption (out) 
        throw;
    }
}
catch(myException& e){
    std::cout<<"second catch\n"; // in the end
}

    return 0;
}