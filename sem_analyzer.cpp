#include "sem_analyzer.hpp"

SemanticAnalyzer::SemanticAnalyzer(ProgramNode* prog) : program(prog), errors(false) {
    curr_env = new Environment(nullptr); // global scope
}

SemanticAnalyzer::~SemanticAnalyzer() {
    while(curr_env != nullptr){
        popScope();
    }
}

void SemanticAnalyzer::pushScope() {
    curr_env = new Environment(curr_env);
}

void SemanticAnalyzer::popScope() {
    if(curr_env != nullptr){
        Environment* old_env = curr_env;
        curr_env = curr_env->getParent();
        delete old_env;
    }
}

bool SemanticAnalyzer::validate() {
    for(size_t i = 0; i< program->func_count; i++){
        size_t param_count = program->functions[i]->param_count;
        DataType* param_types = new DataType[param_count];

        for(size_t j = 0; j< param_count; j++) param_types[j] = (program->functions[i]->param_types[j] == "int") ? DataType::INT : DataType::VOID;

        FunctionSign sign(program->functions[i], program->functions[i]->ret_type, param_types, param_count);

        bool register_func = func_reg.registerFunction(program->functions[i]->name, sign);
        if(!register_func){
            std::cerr << "Semantic Error: Re-declaration of function `" << program->functions[i]->name << "`.\n";
            errors = true;
        }

        bool ok = validateFunction(program->functions[i]);
        if(!ok) {
            return false;
        }
    }

    if(errors) {
        std::cerr << "Semantic Error: Errors detected in the program.\n";
        return false;
    }
    return true;
}

bool SemanticAnalyzer::validateFunction(FunctionAST* func_ast) {
    if(!func_ast) return false;
    pushScope();

    for(size_t i = 0; i< func_ast->param_count; i++){
        curr_env->define(func_ast->param_names[i],func_ast->param_types[i]);
    }

    for(size_t i = 0; i< func_ast->stmnt_count; i++){
        analyze_stmt(func_ast->statements[i]);
    }

    popScope();
    return !errors;
}

void SemanticAnalyzer::analyze_stmt(StatementNode* stmt) {
    if(!stmt) return;

    switch(stmt->type){
        case ASTNodeType::VAR_DECL : {
            auto* decl = static_cast<const VarDeclNode*> (stmt);

            if(!curr_env->define(decl->var_name, decl->d_type)) {
                std::cerr << "Semantic Error: Re-declaration of variable " << decl->var_name << ".\n";
                errors = true; 
            }

            if(decl->initializer) analyze_expr(decl->initializer);
            break;
        }

        case ASTNodeType::ASSIGN_STMT : {
            auto* assign = static_cast<const AssignStmtNode*> (stmt);

            Symbol sym;

            if(!curr_env->lookup(assign->var_name, sym)){
                std::cerr << "Semantic Error: Assignment to undeclared variable " << assign->var_name << ".\n";
                errors = true;
            }
            analyze_expr(assign->value);
            break;
        }

        case ASTNodeType::FOR_LOOP : {
            auto* loop = static_cast<const ForLoopNode*> (stmt);
            pushScope();

            curr_env->define(loop->iter, "int"); // int only for now
            
            analyze_expr(loop->start);
            analyze_expr(loop->step);
            analyze_expr(loop->end);

            for(size_t i = 0; i< loop->body_size; i++){
                analyze_stmt(loop->body[i]);
            }

            popScope();
            break;
        }

        case ASTNodeType::COND_STMT : {
            auto* cond = static_cast<const ConditionalNode*> (stmt);

            analyze_expr(cond->condition);

            pushScope();
            for(size_t i = 0; i< cond->body_size; i++) {
                analyze_stmt(cond->cond_body[i]);
            }

            popScope();

            if(cond->next_cond_body != nullptr){
                pushScope();
                for(size_t i = 0; i< cond->next_body_size; i++) {
                    analyze_stmt(cond->next_cond_body[i]);
                }
                popScope();
            }
            break;
        }

        case ASTNodeType::PRINT_STMT : {
            auto* print = static_cast<const PrintNode*> (stmt);

            analyze_expr(print->value);
            break;
        }

        case ASTNodeType::RTN_STMNT : {
            auto* ret = static_cast<const ReturnNode*> (stmt);
            analyze_expr(ret->expression);
            break;
        }

        default: break;
    }
}

void SemanticAnalyzer::analyze_expr(ExpressionNode* expr) {
    if(!expr) return;

    if(expr->type == ASTNodeType::IDF_EXPR) {
        auto* id = static_cast<const IdentifierNode*> (expr);
        Symbol sym;
        if(!curr_env->lookup(id->name, sym)){
            std::cerr << "Semantic Error: Use of undeclared variable " << id->name << ".\n";
            errors = true;
        }
    }
    else if(expr->type == ASTNodeType::BIN_OP_EXPR){
        auto* bin = static_cast<const BinaryOpNode*> (expr);
        analyze_expr(bin->left);
        analyze_expr(bin->right);
    }
    else if(expr->type == ASTNodeType::FUNC_CALL){
        auto* call = static_cast<const FuncCallNode*> (expr);
        FunctionSign call_sign;

        if(!func_reg.lookupFunction(call->func_name, call_sign)){
            std::cerr << "Semantic Error: Call to undefined function " << call->func_name << ".\n";
            errors = true;
            return;
        }

        if(call->arg_cnt != call_sign.param_cnt){
            std::cerr << "Semantic Error: Argument count mismatch for function `" << call->func_name << "`.\n";
            std::cerr << "Expected " << call_sign.param_cnt << ", got " << call->arg_cnt << ".\n";
            errors = true;
            return;
        }

        for(size_t i = 0; i< call->arg_cnt; i++){
            analyze_expr(call->args[i]);
        }
    }
}

const FunctionRegistry& SemanticAnalyzer::getFuncReg() const {
    return func_reg;
}