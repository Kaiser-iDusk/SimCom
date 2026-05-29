#include <iostream>

#include "parser.hpp"
#include "param_list.hpp"
#include "dynamic_list.hpp"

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

ProgramNode* Parser::parseProgram() {
    DynamicList<FunctionAST*> global_funcs;
    while(peek().getType() == TokenType::NEWLINE) advance();

    while(peek().getType() != TokenType::EOF_TOKEN){
        if(peek().getType() == TokenType::IDENTIFIER && peek().getValue() == "f"){
            global_funcs.push(parseFunc());
        }
        else{
            std::cerr << "Syntax Error: Expected function definition starting with `f` on line " << P_LINE;
            std::cerr << "Got: `" << peek().getValue() << "` in global scope.\n";
            return nullptr;
        }

        while(peek().getType() == TokenType::NEWLINE) advance();
    }

    FunctionAST** final_funcs = new FunctionAST*[global_funcs.getSize()];

    for(size_t i = 0; i< global_funcs.getSize(); i++){
        final_funcs[i] = global_funcs.dataAt(i);
    }

    return new ProgramNode(final_funcs, global_funcs.getSize());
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

    DataType ret_type = (advance().getType() == TokenType::KWINT) ? DataType::INT : DataType::VOID;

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
                std::cerr << "Syntax Error: Trailing comma in parameters list on line " << P_LINE;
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

    DynamicList<StatementNode*> func_body;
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

    return new FunctionAST(func_name, ret_type, final_ptypes, final_pnames, params.getSize(), finalStmts, func_body.getSize());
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
    if(peek().getType() == TokenType::KWIF){
        return parseCondStmt(false);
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

    if(match(TokenType::NEWLINE)){ // void return
        return new ReturnNode(nullptr);
    }

    ExpressionNode* expr = parseExpr();
    if(!expr) return nullptr;

    if(!match(TokenType::NEWLINE)){
        std::cerr << "Expected new line after return statement on line " << P_LINE;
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

    DynamicList<StatementNode*> loop_body;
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

StatementNode* Parser::parseCondStmt(bool isElif) {
    advance(); // consume if/elif

    ExpressionNode* condition = parseExpr();

    if(!condition){
        std::cerr << "Syntax Error: Expected conditional expression after conditional keyword on line " << P_LINE;
        return nullptr;
    }

    if(!match(TokenType::ARROW)){
        std::cerr << "Syntax Error: Expected `->` after conditional declaration on line " << P_LINE;
        delete condition;
        return nullptr;
    }

    if(!match(TokenType::NEWLINE)){
        std::cerr << "Syntax Error: Expected new line after conditional declaration on line " << P_LINE;
        delete condition;
        return nullptr;
    }

    DynamicList<StatementNode*> cond_body;
    while(!isEnd() && peek().getType() != TokenType::KWELIF && 
        peek().getType() != TokenType::KWELSE && peek().getType() != TokenType::KWEND){
        if(peek().getType() == TokenType::NEWLINE){
            advance();
            continue;
        }
        StatementNode* stmt = parseStmt();
        if(stmt) cond_body.push(stmt);
    }

    DynamicList<StatementNode*> next_cond_body;
    if(peek().getType() == TokenType::KWELIF){
        next_cond_body.push(parseCondStmt(true));
    }

    else if(match(TokenType::KWELSE)){
        if(!match(TokenType::ARROW)){
            std::cerr << "Syntax Error: Expected `->` after conditional declaration on line " << P_LINE;
            delete condition;
            return nullptr;
        }

        if(!match(TokenType::NEWLINE)){
            std::cerr << "Syntax Error: Expected new line after conditional declaration on line " << P_LINE;
            delete condition;
            return nullptr;
        }

        while(!isEnd() && peek().getType() != TokenType::KWEND){
            if(peek().getType() == TokenType::NEWLINE){
                advance();
                continue;
            }
            StatementNode* stmt = parseStmt();
            if(stmt) next_cond_body.push(stmt);
        }

        if(!match(TokenType::KWEND)){
            std::cerr << "Syntax Error: Expected `end` after conditional body on line " << P_LINE;
            std::cerr << "Note: Usage if <condition expr> ->\n ...\n elif <condition> ->\n ...\n else -> ...\n end\n";
            delete condition;
            return nullptr;
        }
    }

    else{ // no elif or else found
        if(!match(TokenType::KWEND)){
            std::cerr << "Syntax Error: Expected `end` after conditional body on line " << P_LINE;
            std::cerr << "Note: Usage if <condition expr> ->\n ...\n elif <condition> ->\n ...\n else -> ...\n end\n";
            delete condition;
            return nullptr;
        }
    }    

    StatementNode** final_cond_body = new StatementNode*[cond_body.getSize()];
    StatementNode** final_next_cond_body = new StatementNode*[next_cond_body.getSize()];
    for(size_t i = 0; i< cond_body.getSize(); i++){
        final_cond_body[i] = cond_body.dataAt(i);
    }

    for(size_t i = 0; i< next_cond_body.getSize(); i++){
        final_next_cond_body[i] = next_cond_body.dataAt(i);
    }

    return new ConditionalNode(condition, final_cond_body, cond_body.getSize(), final_next_cond_body, next_cond_body.getSize());
}

ExpressionNode* Parser::parseExpr() {
    return parseEquality();
}

ExpressionNode* Parser::parseEquality() {
    ExpressionNode* left = parseRelational();
    if(!left) {
        std::cerr << "Syntax Error: Expected valid expression on line " << P_LINE;
        return nullptr;
    }

    while(!isEnd() && (peek().getType() == TokenType::KWEQUAL || peek().getType() == TokenType::KWNEQUAL)) {
        std::string op = advance().getValue();

        ExpressionNode* right = parseRelational();
        if(!right){
            std::cerr << "Syntax Error: Expected valid expression trailing binary operator " << op << " on line " << P_LINE;
            delete left;
            return nullptr;
        }

        left = new BinaryOpNode(left, op, right);
    }

    return left;
}

ExpressionNode* Parser::parseRelational() {
    ExpressionNode* left = parseAdditive();
    if(!left) {
        std::cerr << "Syntax Error: Expected valid expression on line " << P_LINE;
        return nullptr;
    }

    while(!isEnd() && (peek().getType() == TokenType::KWLT || peek().getType() == TokenType::KWGT ||
        peek().getType() == TokenType::KWGET || peek().getType() == TokenType::KWLET)) {
        std::string op = advance().getValue();

        ExpressionNode* right = parseAdditive();
        if(!right){
            std::cerr << "Syntax Error: Expected valid expression trailing binary operator " << op << " on line " << P_LINE;
            delete left;
            return nullptr;
        }

        left = new BinaryOpNode(left, op, right);
    }

    return left;
}

ExpressionNode* Parser::parseAdditive() {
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
        if(peekNext().getType() == TokenType::LPAREN){
            // func call
            return parseFuncCallExpr();
        }
        return new IdentifierNode(advance().getValue());
    }

    std::cerr << "Syntax Error: Expected number, identifier or `(` on line " << P_LINE;
    return nullptr;
}

ExpressionNode* Parser::parseFuncCallExpr() {
    std::string func_name = advance().getValue(); // consume function name

    advance(); // consume '('

    DynamicList<ExpressionNode*> args;
    while(!isEnd() && peek().getType() != TokenType::RPAREN) {
        args.push(parseExpr());

        if(peek().getType() == TokenType::COMMA){
            if(peekNext().getType() == TokenType::RPAREN){
                std::cerr << "Syntax Error: Expected argument to function but got empty argument on line " << P_LINE;
                return nullptr;
            }
            advance();
            continue;
        }
    }

    if(!match(TokenType::RPAREN)){
        std::cerr << "Syntax Error: Expected `)` enclosing function on line " << P_LINE;
        return nullptr;
    }

    ExpressionNode** final_args = new ExpressionNode*[args.getSize()];
    for(size_t i = 0; i< args.getSize(); i++){
        final_args[i] = args.dataAt(i);
    }

    return new FuncCallNode(func_name, final_args, args.getSize());
}