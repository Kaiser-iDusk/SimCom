#include "stmt_list.hpp"

#define MAX_CAPACITY 4

StatementList::StatementList() : capacity(MAX_CAPACITY), size(0) {
    data = new StatementNode*[capacity];
}

StatementList::~StatementList() {
    delete[] data;
}

size_t StatementList::getSize() const { return size; }

StatementNode* StatementList::dataAt(size_t idx) const { 
    if(idx >= 0 && idx < size) return data[idx];
    return nullptr; 
}

void StatementList::realloc() {
    capacity <<= 1;
    StatementNode** newData = new StatementNode*[capacity];
    for(size_t i = 0; i< size; i++){
        newData[i] = data[i];
    }
    delete[] data;
    data = newData;
}

void StatementList::push(StatementNode* stmt){
    if(size >= capacity) realloc();
    data[size++] = stmt;
}