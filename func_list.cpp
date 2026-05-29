#include "func_list.hpp"

#define MAX_CAPACITY 8

FuncList::FuncList() : capacity(MAX_CAPACITY), size(0) {
    functions = new FunctionAST*[capacity];
}

FuncList::~FuncList() {
    delete[] functions;
}

size_t FuncList::getSize() const { return size; }

FunctionAST* FuncList::funcAt(size_t idx) const { 
    if(idx >= 0 && idx < size) return functions[idx];
    return nullptr; 
}

void FuncList::realloc() {
    capacity <<= 1;
    FunctionAST** newData = new FunctionAST*[capacity];
    for(size_t i = 0; i< size; i++){
        newData[i] = functions[i];
    }
    delete[] functions;
    functions = newData;
}

void FuncList::push(FunctionAST* func){
    if(size >= capacity) realloc();
    functions[size++] = func;
}