#include "string.h"

//private

size_t My_String::get_size() const{
    if (is_SSO()) return storage.sso.size >> 2;
    return storage.heap.size >> 2;
}

void My_String::set_size(size_t newSize){
    if (is_SSO()){
        size_t flags = storage.sso.size & FLAGS_MASK;
        storage.sso.size = (newSize << 2) | flags;
    }
    else{
        size_t flags = storage.heap.size & FLAGS_MASK;
        storage.heap.size = (newSize << 2) | flags;
    }
}

void My_String::set_SSO(bool flag){
    if (flag) storage.sso.size |= SSO_FLAG;
    else storage.heap.size &= ~SSO_FLAG;
}

void My_String::set_COW(bool flag) const{
    if (flag) storage.heap.size |= COW_FLAG;
    else storage.heap.size &= ~COW_FLAG;
}

void My_String::grow_and_push(char ch, size_t length){
    size_t newSize = length + 1;
    size_t newCapacity = newSize * 2;

    char* newData = new char[newCapacity + 1];

    if (is_SSO()){
        std::memcpy(newData, storage.sso.data, length);
        set_SSO(false);
    }
    else{
        std::memcpy(newData, storage.heap.data, length);
        release_heap();
    }

    newData[length] = ch;
    newData[newSize] = '\0';

    storage.heap.data = newData;
    storage.heap.capacity = newCapacity;
    storage.heap.refCount = new size_t(1);
    storage.heap.size = newSize << 2;
}

void My_String::release_heap(){
    --(*storage.heap.refCount); //min ref count is 1 so when it becomes 0 delete memory

    if (*storage.heap.refCount == 0){
        delete[] storage.heap.data;
        delete storage.heap.refCount;
    }
}

//public functions

bool My_String::is_SSO() const{
    return storage.sso.size & SSO_FLAG;
}

bool My_String::is_COW() const{
    if (is_SSO()) return storage.sso.size & COW_FLAG;
    return storage.heap.size & COW_FLAG;
}

My_String::My_String(){
    storage.sso.size = SSO_FLAG;
    storage.sso.data[0] = '\0';
}

My_String::My_String(const char* str){
    if (str == nullptr) str = "";

    size_t length = std::strlen(str);

    if(length <= 15){
        storage.sso.size = SSO_FLAG;
        set_size(length);
        std::memcpy(storage.sso.data, str, length + 1); //copying str to sso mode data (capacity + data)
    }
    else{
        storage.heap.size = length << 2;
        storage.heap.capacity = length * 2;
        storage.heap.data = new char[storage.heap.capacity + 1];
        storage.heap.refCount = new size_t(1); // one string owns the memory
        std::memcpy(storage.heap.data, str, length + 1); //copying str to heap data
    }
}

My_String::My_String(const My_String& other){
    size_t length = other.get_size();

    if (other.is_SSO()){
        storage.sso.size = other.storage.sso.size;

        std::memcpy(storage.sso.data,
                    other.storage.sso.data,
                    length + 1);
    }
    else{
        storage.heap.size = other.storage.heap.size;
        storage.heap.capacity = other.storage.heap.capacity;

        storage.heap.data = other.storage.heap.data; // both share the same mem address
        storage.heap.refCount = other.storage.heap.refCount;
        ++(*storage.heap.refCount); //incremening count of shared address objs
        set_COW(true);
        other.set_COW(true); //both set to cow mode
    }
}

My_String& My_String::operator=(const My_String& other){
    if (this == &other){
        return *this;
    }

    if (!is_SSO()){
        release_heap(); //realeasing current heap mem tomake a new one
    }

    size_t length = other.get_size();

    if (other.is_SSO()){
        set_SSO(true);

        storage.sso.size = other.storage.sso.size;

        std::memcpy(storage.sso.data,
                    other.storage.sso.data,
                    length + 1);
    }
    else{
        storage.heap.size = other.storage.heap.size;
        storage.heap.capacity = other.storage.heap.capacity;

        storage.heap.data = other.storage.heap.data;
        storage.heap.refCount = other.storage.heap.refCount;

        ++(*storage.heap.refCount);

        set_COW(true);
        other.set_COW(true);
    }

    return *this;
}

My_String::~My_String(){
    if (!is_SSO()){
        release_heap();
    }
}

char* My_String::data(){
    if (is_SSO()) return storage.sso.data;

    return storage.heap.data;
}

const char* My_String::data() const{
    if (is_SSO()) return storage.sso.data;

    return storage.heap.data;
}

size_t My_String::size() const{
    return get_size();
}

size_t My_String::capacity() const{
    if (is_SSO()) return 15;

    return storage.heap.capacity;
}

void My_String::push_back(char ch){
    size_t length = get_size();

    if (is_SSO() && length < 15){
        storage.sso.data[length] = ch;
        storage.sso.data[length + 1] = '\0';

        set_size(length + 1);
    }
    else if (is_SSO() && length == 15){
        grow_and_push(ch, length);
    }
    else if (length < storage.heap.capacity){
        if (is_COW()){
            char* newData = new char[storage.heap.capacity + 1];
            std::memcpy(newData, storage.heap.data, length + 1);
            release_heap(); //shared mem increment
            storage.heap.data = newData;
            storage.heap.refCount = new size_t(1); //own ref count set to 1
            set_COW(false); //cow mode is off after push_back in heap mode 
        }
        storage.heap.data[length] = ch;
        storage.heap.data[length + 1] = '\0';
        set_size(length + 1);
    }
    else{
        grow_and_push(ch, length);
    }
}

bool My_String::operator==(const My_String& other) const{
    size_t length = get_size();

    if (length != other.get_size()){
        return false;
    }

    for (size_t i = 0; i < length; ++i){
        if ((*this)[i] != other[i]){
            return false;
        }
    }

    return true;
}

const char& My_String::operator[](size_t index) const{
    if (is_SSO()) {
        return storage.sso.data[index];
    }

    return storage.heap.data[index];
}
