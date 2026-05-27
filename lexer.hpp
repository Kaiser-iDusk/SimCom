#ifndef _LEXER_HPP
#define _LEXER_HPP

#include <string>
#include <unordered_map>

#include "token_array.hpp"

class Lexer {
    private:
    std::string src;
    std::unordered_map<std::string, TokenType> keywords;
    size_t pos;
    size_t line;

    char peek() const;
    char peekNext() const;
    char advance();

    public:
    explicit Lexer(std::string src);

    void tokenize(TokenArray& tokens);
};

#endif