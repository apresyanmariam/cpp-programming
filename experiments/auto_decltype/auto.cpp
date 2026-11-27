auto x = 10; // int
auto y = 3.14; // double
auto c = 'a'; // char
auto b = true; // bool

x = 4.9;       // converts to int - 4

auto x; // error not initialized


int x = 10;
int& ref = x;
auto a = ref; // int not int&

a = 99; //a is 99 but x is 10

//but if we do
auto& b = ref; //int&
b = 99; // x is now 99

//////////////////////////////////////
const int x = 10;

auto a = x; // int
auto& b = x; // const int&
const auto c = x; // const int


//////////////////////////////////
int x = 10;

int* const p = &x;  // const pointer
auto a = p; // int* const is ignored

//but if we do
const int x = 10;

const int* p = &x;  // const int but pointer is mutable
auto a = p; // const int*