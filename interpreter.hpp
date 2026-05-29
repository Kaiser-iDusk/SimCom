#ifndef _INTERPRETER_HPP
#define _INTERPRETER_HPP

#include "ast.hpp"
#include "func_registry.hpp"
#include "runtime_env.hpp"

struct ReturnException {
    int value;
};

class Interpreter {
    private:
    RunTimeEnv* globals;
    RunTimeEnv* curr_env;

    FunctionRegistry func_reg;

    void executeStmt(StatementNode* stmt);
    int evaluateExpr(ExpressionNode* expr);
    int evaluateFunc(FunctionAST* func_root, int* args, size_t arg_cnt, RunTimeEnv* parent_env);

    public:
    Interpreter(const FunctionRegistry& funcReg);
    ~Interpreter();

    void interpret(ProgramNode* program, int* args, size_t arg_cnt);
};

#endif