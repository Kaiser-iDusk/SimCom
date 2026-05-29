#ifndef _AST_HPP
#define _AST_HPP

#include <string>
#include "data_type.hpp"

enum class ASTNodeType{
    VAR_DECL, FOR_LOOP, RTN_STMNT,
    IDF_EXPR, NUM_EXPR, 
    ASSIGN_STMT, PRINT_STMT,
    BIN_OP_EXPR, COND_STMT,
    FUNC_CALL
};

struct ASTNode {
    ASTNodeType type;
    explicit ASTNode(ASTNodeType t) : type(t) {}
    virtual ~ASTNode() = default;
};

struct ExpressionNode : public ASTNode {
    explicit ExpressionNode(ASTNodeType t) : ASTNode(t) {}
};

struct NumberNode : public ExpressionNode {
    std::string value;
    explicit NumberNode(std::string val) : ExpressionNode(ASTNodeType::NUM_EXPR), value(std::move(val)) {}
};

struct IdentifierNode : public ExpressionNode {
    std::string name;
    explicit IdentifierNode(std::string nm) : ExpressionNode(ASTNodeType::IDF_EXPR), name(std::move(nm)) {}
};

struct BinaryOpNode : public ExpressionNode {
    ExpressionNode* left;
    ExpressionNode* right;
    std::string op;

    BinaryOpNode(ExpressionNode* l, std::string& op, ExpressionNode* r) : ExpressionNode(ASTNodeType::BIN_OP_EXPR),
        left(l), op(std::move(op)), right(r) {}

    ~BinaryOpNode() {
        delete left;
        delete right;
    }
};

struct FuncCallNode : public ExpressionNode {
    std::string func_name;
    ExpressionNode** args;
    size_t arg_cnt;

    FuncCallNode(const std::string& fn, ExpressionNode** args, size_t cnt) : ExpressionNode(ASTNodeType::FUNC_CALL),
        func_name(std::move(fn)), args(args), arg_cnt(cnt) {}

    ~FuncCallNode() {
        for(size_t i = 0; i< arg_cnt; i++){
            delete args[i];
        }
        delete[] args;
    }
};

struct StatementNode : public ASTNode {
    explicit StatementNode(ASTNodeType t) : ASTNode(t) {}
};

struct VarDeclNode : public StatementNode {
    std::string d_type;
    std::string var_name;

    ExpressionNode* initializer;

    VarDeclNode(std::string type, std::string name, ExpressionNode* init) : StatementNode(ASTNodeType::VAR_DECL), d_type(std::move(type)), var_name(std::move(name)), initializer(init) {}

    ~VarDeclNode() override {
        if(initializer) delete initializer;
    }
};

struct AssignStmtNode : public StatementNode {
    std::string var_name;
    ExpressionNode* value;

    AssignStmtNode(std::string name, ExpressionNode* val) : StatementNode(ASTNodeType::ASSIGN_STMT), var_name(std::move(name)), value(val) {}

    ~AssignStmtNode() override {
        delete value;
    }
};

struct PrintNode : public StatementNode {
    ExpressionNode* value;

    explicit PrintNode(ExpressionNode* val) : StatementNode(ASTNodeType::PRINT_STMT), value(val) {}

    ~PrintNode() override {
        delete value;
    }
};

struct ReturnNode : public StatementNode {
    ExpressionNode* expression;
    
    ReturnNode(ExpressionNode* expr = nullptr) : StatementNode(ASTNodeType::RTN_STMNT), expression(expr) {}

    ~ReturnNode() {
        delete expression;
    }
};

struct ForLoopNode : public StatementNode {
    std::string iter;
    ExpressionNode* start;
    ExpressionNode* step;
    ExpressionNode* end;

    StatementNode** body;
    size_t body_size;

    ForLoopNode(std::string iterator, ExpressionNode* start, ExpressionNode* step, ExpressionNode* end,
        StatementNode** body, size_t size) :  StatementNode(ASTNodeType::FOR_LOOP), iter(std::move(iterator)),
        start(start), step(step), end(end), body(body), body_size(size) {}

    ~ForLoopNode() override {
        delete start;
        delete step;
        delete end;

        for(size_t i = 0; i< body_size; i++) {
            delete body[i];
        }
        delete[] body;
    }
};

struct ConditionalNode : public StatementNode {
    ExpressionNode* condition;

    StatementNode** cond_body;
    size_t body_size;

    StatementNode** next_cond_body;
    size_t next_body_size;

    ConditionalNode(ExpressionNode* cond, StatementNode** ifstmt, size_t ifsz,
        StatementNode** elsestmt, size_t elsesz) : StatementNode(ASTNodeType::COND_STMT), condition(cond),
            cond_body(ifstmt), body_size(ifsz), 
            next_cond_body(elsestmt), next_body_size(elsesz) {}

    ~ConditionalNode() override {
        delete condition;
        if(cond_body){
            for(size_t i = 0; i< body_size; i++) delete cond_body[i];
            delete[] cond_body;
        }
        if(next_cond_body){
            for(size_t i = 0; i< next_body_size; i++) delete next_cond_body[i];
            delete[] next_cond_body;
        }
    }
};

struct FunctionAST {
    std::string name;

    DataType ret_type;

    std::string* param_types;
    std::string* param_names;
    size_t param_count;

    StatementNode** statements;
    size_t stmnt_count;

    FunctionAST(std::string fn_name, DataType& ret_type, 
        std::string* pTypes, std::string* pNames, size_t pCnt,
        StatementNode** stmts, size_t count) 
        : name(std::move(fn_name)), ret_type(ret_type),
        param_types(pTypes), param_names(pNames), param_count(pCnt),
        statements(stmts), stmnt_count(count) {}

    ~FunctionAST() {
        delete[] param_types;
        delete[] param_names;

        for(size_t i = 0; i< stmnt_count; i++){
            delete statements[i];
        }
        delete[] statements;
    }

    void print(int indent = 1) const;
};

struct ProgramNode {
    FunctionAST** functions;
    size_t func_count;
    
    ProgramNode(FunctionAST** funcs, size_t count) : functions(funcs), func_count(count) {}

    ~ProgramNode() {
        if(functions) {
            for(size_t i = 0; i< func_count; i++){
                delete functions[i];
            }
            delete[] functions;
        }
    }

    void print(int indent = 0) const;
};

#endif