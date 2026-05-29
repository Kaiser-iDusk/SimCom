#ifndef _TOKEN_ARRAY_HPP
#define _TOKEN_ARRAY_HPP

#include "token.hpp"

class TokenArray {
    private:

    Token* data;
    size_t capacity;
    size_t size;

    void resize();

    public:

    TokenArray();

    ~TokenArray();

    TokenArray(const TokenArray&) = delete;

    TokenArray& operator=(const TokenArray&) = delete;

    void push(const Token& token);

    size_t getSize() const;

    const Token& operator[](size_t index) const;
};

#endif