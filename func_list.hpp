#ifndef _FUNC_LIST_HPP
#define _FUNC_LIST_HPP

#include<string>
#include "ast.hpp"

class FuncList {
    FunctionAST** functions;
    
    size_t capacity;
    size_t size;

    void realloc();

    public:
    FuncList();
    ~FuncList();

    size_t getSize() const;
    FunctionAST* funcAt(size_t idx) const;

    void push(FunctionAST* func);
};

#endif