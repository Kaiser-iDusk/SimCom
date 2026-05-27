#ifndef _PARSER_HPP
#define _PARSER_HPP

#include "token_array.hpp"
#include "ast.hpp"

class Parser {
    private:
    const TokenArray& tokens;
    size_t current;

    const Token& peek() const;
    const Token& peekNext() const;
    const Token& advance();
    bool isEnd() const;
    bool match(TokenType type);

    ExpressionNode* parseExpr();
    ExpressionNode* parseEquality();
    ExpressionNode* parseRelational();
    ExpressionNode* parseTerm();
    ExpressionNode* parseFactor();

    StatementNode* parseStmt();
    StatementNode* parseVarDecl();
    StatementNode* parseRetStmt();
    StatementNode* parseForLoop();
    StatementNode* parseAssignStmt();
    StatementNode* parseCondStmt(bool isElif);
    StatementNode* parsePrintStmt();

    public:
    explicit Parser(const TokenArray& ts);
    FunctionAST* parseFunc();
};

#endif