int x = 10;

decltype(x) a; // can beused uninitialized


decltype(x + 1); // int
decltype(42) // int


const int y = 20;
int& ref = x;

decltype(x) a = 30; // int
decltype(y) b = 40; // const int
decltype(ref) c = x; // int&


/////////////////////////
int x = 10;
int& ref = x;
const int cx = 20;

auto a = ref; // int
decltype(auto) b = ref; // int&

auto c = cx; // int
decltype(auto) d = cx; // const int