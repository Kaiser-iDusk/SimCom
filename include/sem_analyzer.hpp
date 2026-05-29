#ifndef _SEM_ANALYZER_HPP
#define _SEM_ANALYZER_HPP

#include "ast.hpp"
#include "sym_table.hpp"
#include "func_registry.hpp"

class SemanticAnalyzer{
    private:
    ProgramNode* program;
    Environment* curr_env;

    FunctionRegistry func_reg;
    bool errors;

    void pushScope();
    void popScope();

    void analyze_stmt(StatementNode* stmt);
    void analyze_expr(ExpressionNode* expr);

    bool validateFunction(FunctionAST* func_root);

    public:
    explicit SemanticAnalyzer(ProgramNode* prog);
    ~SemanticAnalyzer();

    bool validate();
    const FunctionRegistry& getFuncReg() const;
};

#endif