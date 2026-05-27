#include "token_array.hpp"

#define MAX_CAPACITY 8

void TokenArray::resize() {
    capacity <<= 1;
    Token* newData = new Token[capacity];
    for(size_t i = 0; i< size; i++){
        newData[i] = data[i];
    }

    delete[] data;
    data = newData;
}

TokenArray::TokenArray() : capacity(MAX_CAPACITY), size(0) {
    data = new Token[capacity];
}

TokenArray::~TokenArray() {
    delete[] data;
}

void TokenArray::push(const Token& token){
    if(size >= capacity) resize();
    data[size++] = token;
}

size_t TokenArray::getSize() const {
    return size;
}

const Token& TokenArray::operator[](size_t index) const{
    return data[index];
}