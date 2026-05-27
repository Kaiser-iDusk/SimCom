#ifndef _TOKEN_HPP
#define _TOKEN_HPP

#include<string>
#include "token_type.hpp"

class Token {
    private:
        TokenType type;
        std::string value;
        size_t line;

    public:
        Token(TokenType type, std::string value, size_t line) : type(type), value(std::move(value)), line(line){}
        Token() : type(TokenType::UNKNOWN), value(""), line(0) {}

        TokenType getType() const;
        const std::string& getValue() const;
        size_t getLine() const;

        void print() const;
};

#endif