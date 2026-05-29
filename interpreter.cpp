#include <iostream>
#include "interpreter.hpp"

Interpreter::Interpreter(const FunctionRegistry& funcReg) : func_reg(funcReg) {
    globals = new RunTimeEnv(nullptr);
    curr_env = nullptr;
}

Interpreter::~Interpreter() {
    while(curr_env != nullptr) {
        RunTimeEnv* old = curr_env;
        curr_env = curr_env->getParent();
        delete old;
    }
}

void Interpreter::interpret(ProgramNode* program, int* args, size_t arg_cnt){
    for(size_t i = 0; i< program->func_count; i++){
        if(program->functions[i]->name == "main"){
            evaluateFunc(program->functions[i], args, arg_cnt, globals);
            return;
        }
    }

    std::cerr << "Runtime Error: No main function found for entrypoint.\n";
}

int Interpreter::evaluateFunc(FunctionAST* func_root, int* args, size_t arg_cnt, RunTimeEnv* parent_env) {
    if(!func_root) return 0;

    if(func_root->param_count != arg_cnt){
        std::cerr << "Runtime Error: Argument count mismatch for function `" << func_root->name << "`.\n";
        std::cerr << "Expected " << func_root->param_count << ", got " << arg_cnt << ".\n";
        return 0;
    }

    curr_env = new RunTimeEnv(parent_env);
    int ret_val = 0;

    for(size_t i = 0; i< arg_cnt; i++){
        curr_env->define(func_root->param_names[i], args[i]);
    }

    try{
        for(size_t i = 0; i< func_root->stmnt_count; i++){
            executeStmt(func_root->statements[i]);
        }
    }
    catch(const ReturnException& ex){
        ret_val = ex.value;
    }

    RunTimeEnv* frame = curr_env;
    curr_env = curr_env->getParent();
    delete frame;

    return ret_val;
}

void Interpreter::executeStmt(StatementNode* stmt){
    if(!stmt) return;

    switch(stmt->type){
        case ASTNodeType::VAR_DECL : {
            auto* decl = static_cast<const VarDeclNode*> (stmt);
            int val = 0;

            if(decl->initializer){
                val = evaluateExpr(decl->initializer);
            }

            curr_env->define(decl->var_name, val);
            break;
        }

        case ASTNodeType::ASSIGN_STMT : {
            auto* assign = static_cast<const AssignStmtNode*> (stmt);
            int val = evaluateExpr(assign->value);
            curr_env->assign(assign->var_name, val);
            break;
        }

        case ASTNodeType::FOR_LOOP : {
            auto* loop = static_cast<const ForLoopNode*> (stmt);
            int start = evaluateExpr(loop->start);
            int step = evaluateExpr(loop->step);
            int end = evaluateExpr(loop->end);

            curr_env = new RunTimeEnv(curr_env);
            curr_env->assign(loop->iter, start);

            while(curr_env->lookup(loop->iter) < end){
                for(size_t i = 0; i< loop->body_size; i++){
                    executeStmt(loop->body[i]);
                }

                int curr_val = curr_env->lookup(loop->iter);
                curr_env->assign(loop->iter, curr_val + step);
            }

            RunTimeEnv* frame = curr_env;
            curr_env = curr_env->getParent();
            delete frame;

            break;
        }

        case ASTNodeType::COND_STMT : {
            auto* cond = static_cast<const ConditionalNode*> (stmt);
            int cond_val = evaluateExpr(cond->condition);

            if(cond_val != 0){
                // if block
                curr_env = new RunTimeEnv(curr_env);

                try{
                    for(size_t i = 0; i< cond->body_size; i++){
                        executeStmt(cond->cond_body[i]);
                    }
                }
                catch(...){
                    RunTimeEnv* frame = curr_env;
                    curr_env = curr_env->getParent();
                    delete frame;
                    throw;
                }
                RunTimeEnv* frame = curr_env;
                curr_env = curr_env->getParent();
                delete frame;
            }
            else if(cond->next_body_size > 0){
                curr_env = new RunTimeEnv(curr_env);

                try{
                    for(size_t i = 0; i< cond->next_body_size; i++){
                        executeStmt(cond->next_cond_body[i]);
                    }
                }
                catch(...){
                    RunTimeEnv* frame = curr_env;
                    curr_env = curr_env->getParent();
                    delete frame;
                    throw;
                }
                RunTimeEnv* frame = curr_env;
                curr_env = curr_env->getParent();
                delete frame;
            }
            break;
        }

        case ASTNodeType::PRINT_STMT : {
            auto* print = static_cast<const PrintNode*> (stmt);

            int val = evaluateExpr(print->value);

            std::cout << val << "\n";
            break;
        }

        case ASTNodeType::RTN_STMNT : {
            auto* ret = static_cast<const ReturnNode*> (stmt);
            int val = evaluateExpr(ret->expression);
            throw ReturnException{val};
        }

        default: break;
    }
}

int Interpreter::evaluateExpr(ExpressionNode* expr) {
    if(!expr) return 0;

    if(expr->type == ASTNodeType::NUM_EXPR) {
        auto* num = static_cast<const NumberNode*> (expr);
        return std::stoi(num->value);
    }

    if(expr->type == ASTNodeType::IDF_EXPR) {
        auto* id = static_cast<const IdentifierNode*> (expr);
        return curr_env->lookup(id->name);
    }

    if(expr->type == ASTNodeType::BIN_OP_EXPR) {
        auto* bin = static_cast<const BinaryOpNode*> (expr);
        int left = evaluateExpr(bin->left);
        int right = evaluateExpr(bin->right);

        if(bin->op == "+") return left + right;
        if(bin->op == "-") return left - right;
        if(bin->op == "*") return left * right;
        if(bin->op == "/") {
            if(right == 0){
                std::cerr << "Runtime Error: Division by 0 encountered.\n";
                return 0;
            }   
            return left / right;
        }

        if(bin->op == "==") return left == right;
        if(bin->op == "!=") return left != right;
        if(bin->op == ">") return left > right;
        if(bin->op == ">=") return left >= right;
        if(bin->op == "<") return left < right;
        if(bin->op == "<=") return left <= right;
    }

    if(expr->type == ASTNodeType::FUNC_CALL){
        auto* call = static_cast<const FuncCallNode*> (expr);
        FunctionSign sign;

        if(!func_reg.lookupFunction(call->func_name, sign)){
            std::cerr << "Runtime Error: Could not find function `" << call->func_name << "`.\n";
            return 0;
        }

        if(call->arg_cnt != sign.param_cnt){
            std::cerr << "Runtime Error: Argument count mismatch for function `" << call->func_name << "`.\n";
            std::cerr << "Expected " << sign.param_cnt << ", got " << call->arg_cnt << ".\n";
            return 0;
        }

        int* args = new int[call->arg_cnt];
        for(size_t i = 0; i< call->arg_cnt; i++){
            args[i] = evaluateExpr(call->args[i]);
        }

        int ret_val = evaluateFunc(sign.function, args, call->arg_cnt, curr_env);
        delete[] args;
        return ret_val;
    }
    return 0;
}