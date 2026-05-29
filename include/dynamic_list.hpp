#ifndef _DYNAMIC_LIST_HPP
#define _DYNAMIC_LIST_HPP

#include <cstddef>

#define DL_INIT_CAPACITY 6

template<typename T>
class DynamicList {
    T* data;
    
    size_t capacity;
    size_t size;

    void realloc() {
        capacity <<= 1;
        T* newData = new T[capacity];
        for(size_t i = 0; i< size; i++){
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
    }

    public:
    DynamicList() : capacity(DL_INIT_CAPACITY), size(0) {
        data = new T[capacity];
    }

    ~DynamicList() {
        delete[] data;
    }
    
    size_t getSize() const { return size; }

    T dataAt(size_t idx) const {
        if(idx >= 0 && idx < size) return data[idx];
        return nullptr;
    }

    void push(T item) {
        if(size >= capacity) realloc();
        data[size++] = item;
    }
};

#endif