#ifndef _INTERPRETER_HPP
#define _INTERPRETER_HPP

#include "ast.hpp"
#include "runtime_env.hpp"

struct ReturnException {
    int value;
};

class Interpreter {
    private:
    RunTimeEnv* globals;
    RunTimeEnv* curr_env;

    void executeStmt(StatementNode* stmt);
    int evaluateExpr(ExpressionNode* expr);

    public:
    Interpreter();
    ~Interpreter();

    int interpret(FunctionAST* func_root);
};

#endif