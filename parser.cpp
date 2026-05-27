#include <iostream>

#include "parser.hpp"
#include "stmt_list.hpp"
#include "param_list.hpp"

#define P_LINE peek().getLine() << ".\n" 

Parser::Parser(const TokenArray& ts) : tokens(ts), current(0) {}

const Token& Parser::peek() const {
    if(isEnd()) return tokens[tokens.getSize()-1];
    return tokens[current];
}

const Token& Parser::peekNext() const {
    if(current+1 >= tokens.getSize()) return tokens[tokens.getSize()-1];
    return tokens[current+1];
}

const Token& Parser::advance() {
    if(!isEnd()) current++;
    return tokens[current-1];
}

bool Parser::isEnd() const {
    return current >= tokens.getSize() || (tokens[current].getType() == TokenType::EOF_TOKEN);
}

bool Parser::match(TokenType type){
    if(!isEnd() && peek().getType() == type){
        advance();
        return true;
    }
    return false;
}

FunctionAST* Parser::parseFunc() {
    if(peek().getType() != TokenType::IDENTIFIER || peek().getValue() != "f"){
        std::cerr << "Syntax Error: Expected `f` at start of function on line " << P_LINE;
        return nullptr;
    }

    advance();

    if(!match(TokenType::LPAREN)) {
        std::cerr << "Syntax Error: Expected `(` to enclose function return type on line " << P_LINE;
        return nullptr;
    }

    if(peek().getType() != TokenType::KWINT && peek().getType() != TokenType::KWVOID){
        std::cerr << "Syntax Error: Invalid function return type on line " << P_LINE;
        std::cerr << "Note: Expected `int` or `void` as return type.\n";
        return nullptr;
    }

    std::string return_type = advance().getValue();

    if(!match(TokenType::RPAREN)) {
        std::cerr << "Syntax Error: Expected `)` to enclose function return type on line " << P_LINE;
        return nullptr;
    }

    if(!match(TokenType::COLON)) {
        std::cerr << "Syntax Error: Expected `:` after return type specifier of function on line " << P_LINE;
        return nullptr;
    }

    if(peek().getType() != TokenType::IDENTIFIER) {
        std::cerr << "Syntax Error: Expected function name identifier on line " << P_LINE;
        return nullptr;
    }

    std::string func_name = advance().getValue();

    if(!match(TokenType::LPAREN)) {
        std::cerr << "Syntax Error: Expected `(` for argument list on line " << P_LINE;
        return nullptr;
    }

    ParamList params;

    while(!isEnd() && peek().getType() != TokenType::RPAREN) {
        if(peek().getType() != TokenType::KWINT){
            std::cerr << "Syntax Error: Expected parameter data type on line " << P_LINE;
            return nullptr;
        }
        std::string pType = advance().getValue();

        if(peek().getType() != TokenType::IDENTIFIER){
            std::cerr << "Syntax Error: Expected parameter name identifier on line " << P_LINE;
            return nullptr;
        }
        std::string pName = advance().getValue();

        params.push(pType, pName);

        if(peek().getType() == TokenType::COMMA){
            if(peekNext().getType() == TokenType::RPAREN){
                std::cerr << "Syntax Error: Trailing commain parameters list on line " << P_LINE;
                return nullptr;
            }
            advance();
        }
    }

    if(!match(TokenType::RPAREN)) {
        std::cerr << "Syntax Error: Expected `)` for argument list on line " << P_LINE;
        return nullptr;
    }

    if(!match(TokenType::ARROW)) {
        std::cerr << "Syntax Error: Expected `->` after function declaration on line " << P_LINE;
        return nullptr;
    }

    if(!match(TokenType::NEWLINE)) {
        std::cerr << "Syntax Error: Expected newline after function declaration `->` on line " << P_LINE;
        return nullptr;
    }

    StatementList func_body;
    while(!isEnd() && peek().getType() != TokenType::KWEND) {
        if(peek().getType() == TokenType::NEWLINE){
            advance();
            continue;
        }

        StatementNode* stmt = parseStmt();
        if(stmt) {
            func_body.push(stmt);
        }
        else {
            return nullptr;
        }
    }

    if(!match(TokenType::KWEND)) {
        std::cerr << "Syntax Error: Expected `end` after function " << func_name << " declaration on line " << P_LINE;
        return nullptr;
    }

    std::string* final_ptypes = new std::string[params.getSize()];
    std::string* final_pnames = new std::string[params.getSize()];

    for(size_t i = 0; i< params.getSize(); i++){
        final_pnames[i] = params.nameAt(i);
        final_ptypes[i] = params.typeAt(i);
    }

    StatementNode** finalStmts = new StatementNode*[func_body.getSize()];
    for(size_t i = 0; i< func_body.getSize(); i++){
        finalStmts[i] = func_body.dataAt(i);
    }

    return new FunctionAST(func_name, return_type, final_ptypes, final_pnames, params.getSize(), finalStmts, func_body.getSize());
}

StatementNode* Parser::parseStmt() {
    if(peek().getType() == TokenType::KWINT){
        return parseVarDecl();
    }
    if(peek().getType() == TokenType::KWRETURN){
        return parseRetStmt();
    }
    if(peek().getType() == TokenType::KWFOR){
        return parseForLoop();
    }
    if(peek().getType() == TokenType::KWPRINT){
        return parsePrintStmt();
    }
    if(peek().getType() == TokenType::IDENTIFIER){
        return parseAssignStmt();
    }

    std::cerr << "Syntax Error: Unrecognized statement structure beginning on line " << P_LINE;
    advance();
    return nullptr;
}

StatementNode* Parser::parseVarDecl() {
    std::string d_type = advance().getValue();

    if(peek().getType() != TokenType::IDENTIFIER){
        std::cerr << "Syntax Error: Expected variable name after `int` on line " << P_LINE;
        return nullptr;
    }

    ExpressionNode* initializer = nullptr;

    std::string var_name = advance().getValue();

    if(match(TokenType::ASSIGN)){
        initializer = parseExpr();
        if(!initializer) {
            std::cerr << "Syntax Error: Expected valid expression trailing `=` after variable declaration on line " << P_LINE;
            return nullptr;
        }
    }

    if(!match(TokenType::NEWLINE) && !isEnd()) {
        std::cerr << "Syntax Error: Expected newline after variable declaration on line " << P_LINE;
        if(initializer) delete initializer;
        return nullptr;
    }

    return new VarDeclNode(d_type, var_name, initializer);
}

StatementNode* Parser::parseAssignStmt() {
    std::string var_name = advance().getValue();

    if(!match(TokenType::ASSIGN)){
        std::cerr << "Syntax Error: Expected valid expression trailing `=` after identifier on line " << P_LINE;
        return nullptr;
    }

    ExpressionNode* value = parseExpr();
    if(!value) {
        std::cerr << "Syntax Error: Expected valid expression trailing `=` after identiier assignment on line " << P_LINE;
        return nullptr;
    }

    if(!match(TokenType::NEWLINE) && !isEnd()) {
        std::cerr << "Syntax Error: Expected newline after variable assignment on line " << P_LINE;
        delete value;
        return nullptr;
    }

    return new AssignStmtNode(var_name, value);
}

StatementNode* Parser::parsePrintStmt() {
    advance();

    if(!match(TokenType::LPAREN)){
        std::cerr << "Syntax Error: Expected `(` after print keyword on line " << P_LINE;
        return nullptr;
    }

    ExpressionNode* value = parseExpr();
    if(!value){
        std::cerr << "Syntax Error: Expected expression within print() statement on line " << P_LINE;
        return nullptr;
    }

    if(!match(TokenType::RPAREN)){
        std::cerr << "Syntax Error: Expected `)` after print keyword on line " << P_LINE;
        delete value;
        return nullptr;
    }

    if(!match(TokenType::NEWLINE) && !isEnd()) {
        std::cerr << "Syntax Error: Expected newline after print statement on line " << P_LINE;
        delete value;
        return nullptr;
    }

    return new PrintNode(value);
}

StatementNode* Parser::parseRetStmt(){
    advance();

    ExpressionNode* expr = parseExpr();
    if(!expr) return nullptr;

    if(!match(TokenType::NEWLINE) && !isEnd()) {
        delete expr;
        std::cerr << "Syntax Error: Expected new line after return statement on line " << P_LINE;
        return nullptr;
    }
    return new ReturnNode(expr);
}

StatementNode* Parser::parseForLoop() {
    advance();

    if(peek().getType() != TokenType::IDENTIFIER){
        std::cerr << "Syntax Error: Expected iterator after `for` on line " << P_LINE;
        return nullptr;
    }

    std::string iterator = advance().getValue();

    if(!match(TokenType::ASSIGN)){
        std::cerr << "Syntax Error: Expected `=` on line " << P_LINE;
        std::cerr << "Note: Usage for <iterator> = <start> : <step> : <end> ->\n ...\n end\n";
        return nullptr;
    }

    ExpressionNode* start = parseExpr();

    if(!match(TokenType::COLON)){
        std::cerr << "Syntax Error: Expected `:` on line " << P_LINE;
        std::cerr << "Note: Usage for <iterator> = <start> : <step> : <end> ->\n ...\n end\n";
        delete start;
        return nullptr;
    }

    ExpressionNode* step = parseExpr();

    if(!match(TokenType::COLON)){
        std::cerr << "Syntax Error: Expected `:` on line " << P_LINE;
        std::cerr << "Note: Usage for <iterator> = <start> : <step> : <end> ->\n ...\n end\n";
        delete start;
        delete step;
        return nullptr;
    }

    ExpressionNode* end = parseExpr();

    if(!match(TokenType::ARROW)){
        std::cerr << "Syntax Error: Expected `->` after loop range definition on line " << P_LINE;
        std::cerr << "Note: Usage for <iterator> = <start> : <step> : <end> ->\n ...\n end\n";
        delete start;
        delete step;
        delete end;
        return nullptr;
    }

    StatementList loop_body;
    while(!isEnd() && peek().getType() != TokenType::KWEND){
        if(peek().getType() == TokenType::NEWLINE){
            advance();
            continue;
        }
        StatementNode* stmt = parseStmt();
        if(stmt) loop_body.push(stmt);
    }

    if(!match(TokenType::KWEND)){
        std::cerr << "Syntax Error: Expected `end` after loop range body on line " << P_LINE;
        std::cerr << "Note: Usage for <iterator> = <start> : <step> : <end> ->\n ...\n end\n";
        delete start;
        delete step;
        delete end;
        return nullptr;
    }

    StatementNode** final_body = new StatementNode*[loop_body.getSize()];
    for(size_t i = 0; i< loop_body.getSize(); i++){
        final_body[i] = loop_body.dataAt(i);
    }

    return new ForLoopNode(iterator, start, step, end, final_body, loop_body.getSize());
}

ExpressionNode* Parser::parseExpr() {
    ExpressionNode* left = parseTerm();
    if(!left) {
        std::cerr << "Syntax Error: Expected valid expression on line " << P_LINE;
        return nullptr;
    }

    while(!isEnd() && (peek().getType() == TokenType::PLUS || peek().getType() == TokenType::MINUS)) {
        std::string op = advance().getValue();

        ExpressionNode* right = parseTerm();
        if(!right){
            std::cerr << "Syntax Error: Expected valid expression trailing binary operator " << op << " on line " << P_LINE;
            delete left;
            return nullptr;
        }

        left = new BinaryOpNode(left, op, right);
    }

    return left;
}

ExpressionNode* Parser::parseTerm() {
    ExpressionNode* left = parseFactor();
    if(!left){
        std::cerr << "Syntax Error: Expected valid expression on line " << P_LINE;
        return nullptr;
    }

    while(!isEnd() && (peek().getType() == TokenType::STAR || peek().getType() == TokenType::FWDSLASH)) {
        std::string op = advance().getValue();

        ExpressionNode* right = parseFactor();
        if(!right){
            std::cerr << "Syntax Error: Expected valid expression trailing binary operator " << op << " on line " << P_LINE;
            delete left;
            return nullptr;
        }

        left = new BinaryOpNode(left, op, right);
    }

    return left;
}

ExpressionNode* Parser::parseFactor() {
    if(match(TokenType::LPAREN)) {
        ExpressionNode* expr = parseExpr();
        if(!expr) return nullptr;

        if(!match(TokenType::RPAREN)) {
            std::cerr << "Syntax Error: Expected `)` on line " << P_LINE;
            delete expr;
            return nullptr;
        }
        return expr;
    }

    if(peek().getType() == TokenType::NUMBER) {
        return new NumberNode(advance().getValue());
    }

    if(peek().getType() == TokenType::IDENTIFIER) {
        return new IdentifierNode(advance().getValue());
    }

    std::cerr << "Syntax Error: Expected number, identifier or `(` on line " << P_LINE;
    return nullptr;
}