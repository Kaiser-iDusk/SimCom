#ifndef _SEM_ANALYZER_HPP
#define _SEM_ANALYZER_HPP

#include "ast.hpp"
#include "sym_table.hpp"

class SemanticAnalyzer{
    private:
    Environment* curr_env;
    bool errors;

    void pushScope();
    void popScope();

    void analyze_stmt(StatementNode* stmt);
    void analyze_expr(ExpressionNode* expr);

    public:
    SemanticAnalyzer();
    ~SemanticAnalyzer();

    bool validate(FunctionAST* func_ast);
};

#endif