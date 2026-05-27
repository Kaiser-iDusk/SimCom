#include <iostream>
#include "token.hpp"

TokenType Token::getType() const { return type; }

const std::string& Token::getValue() const { return value; }

size_t Token::getLine() const { return line; }

void Token::print() const {
    std::cout << "Line: " << line << " | Type: " << (int) type << " | Value: [" << value << "]\n"; 
}