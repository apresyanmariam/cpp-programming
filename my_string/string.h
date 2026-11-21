#include <iostream>
#include <cstring>
#include <cstddef>

class My_String{
private:
    union Memory{
        struct Heap_mode{
            size_t capacity;
            char* data;
            size_t* refCount;
            size_t size;
        };

        struct SSO_mode{
            char data[16];
            size_t size;
        };

        Heap_mode heap;
        SSO_mode sso;
    };
    
    //copy constr works with const obj and set_cow must change its storage parameters so declaring mutable to access storage
    mutable Memory storage;

    static constexpr size_t SSO_FLAG = 1;
    static constexpr size_t COW_FLAG = 2;
    static constexpr size_t FLAGS_MASK = 3;

    size_t get_size() const;

    void set_size(size_t newSize);

    void set_SSO(bool flag);

    void set_COW(bool flag) const;

    void grow_and_push(char ch, size_t length);

    void release_heap();

public:
    //public is_SSO and is_COW to use in main for experiments
    bool is_SSO() const;

    bool is_COW() const;

    My_String();

    My_String(const char* str);

    My_String(const My_String& other);

    My_String& operator=(const My_String& other);

    ~My_String();

    char* data();

    const char* data() const;

    size_t size() const;

    size_t capacity() const;

    void push_back(char ch);

    bool operator==(const My_String& other) const;

    const char& operator[](size_t index) const;
};

