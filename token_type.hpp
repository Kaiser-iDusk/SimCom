#ifndef _TOKEN_TYPE_HPP
#define _TOKEN_TYPE_HPP

enum class TokenType {
    //Specific keywords
    KWINT, KWVOID, KWRETURN, KWEND, KWFOR, KWPRINT,

    //Identifiers and Core primitives
    IDENTIFIER, NUMBER,

    //Operators & Symbols
    ARROW, COMMA, COLON, ASSIGN, LPAREN, RPAREN,
    PLUS, MINUS, STAR, FWDSLASH,

    //Control flow
    KWIF, KWELIF, KWELSE,

    //Comparators
    KWEQUAL, KWNEQUAL, KWGT, KWLT, KWGET, KWLET,

    //System
    NEWLINE, EOF_TOKEN, UNKNOWN
};

#endif