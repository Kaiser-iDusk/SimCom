#include "param_list.hpp"

#define MAX_CAPACITY 4

ParamList::ParamList() : capacity(MAX_CAPACITY), size(0) {
    types = new std::string[capacity];
    names = new std::string[capacity];
}

ParamList::~ParamList() {
    delete[] types;
    delete[] names;
}

size_t ParamList::getSize() const { return size; }

const std::string& ParamList::typeAt(size_t idx) const { 
    if(idx >= 0 && idx < size) return types[idx];
    return ""; 
}

const std::string& ParamList::nameAt(size_t idx) const { 
    if(idx >= 0 && idx < size) return names[idx];
    return ""; 
}

void ParamList::realloc() {
    capacity <<= 1;
    std::string* newTypes = new std::string[capacity];
    std::string* newNames = new std::string[capacity];
    for(size_t i = 0; i< size; i++){
        newTypes[i] = types[i];
        newNames[i] = names[i];
    }
    delete[] types;
    delete[] names;
    types = newTypes;
    names = newNames;
}

void ParamList::push(std::string& t, std::string& n){
    if(size >= capacity) realloc();
    types[size] = t;
    names[size++] = n;
}