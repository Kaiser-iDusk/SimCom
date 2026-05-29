#include "expr_list.hpp"

#define MAX_CAPACITY 4

ExpressionList::ExpressionList() : capacity(MAX_CAPACITY), size(0) {
    data = new ExpressionNode*[capacity];
}

ExpressionList::~ExpressionList() {
    delete[] data;
}

size_t ExpressionList::getSize() const { return size; }

ExpressionNode* ExpressionList::dataAt(size_t idx) const { 
    if(idx >= 0 && idx < size) return data[idx];
    return nullptr; 
}

void ExpressionList::realloc() {
    capacity <<= 1;
    ExpressionNode** newData = new ExpressionNode*[capacity];
    for(size_t i = 0; i< size; i++){
        newData[i] = data[i];
    }
    delete[] data;
    data = newData;
}

void ExpressionList::push(ExpressionNode* stmt){
    if(size >= capacity) realloc();
    data[size++] = stmt;
}