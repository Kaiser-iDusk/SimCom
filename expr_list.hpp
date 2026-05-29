#ifndef _EXPR_LIST_HPP
#define _EXPR_LIST_HPP

#include "ast.hpp"

class ExpressionList {
    ExpressionNode** data;
    
    size_t capacity;
    size_t size;

    void realloc();

    public:
    ExpressionList();
    ~ExpressionList();

    size_t getSize() const;
    ExpressionNode* dataAt(size_t idx) const;

    void push(ExpressionNode* stmt);
};

#endif