#ifndef _STMT_LIST_HPP
#define _STMT_LIST_HPP

#include "ast.hpp"

class StatementList {
    StatementNode** data;
    
    size_t capacity;
    size_t size;

    void realloc();

    public:
    StatementList();
    ~StatementList();

    size_t getSize() const;
    StatementNode* dataAt(size_t idx) const;

    void push(StatementNode* stmt);
};

#endif