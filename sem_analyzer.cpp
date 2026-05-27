#include "sem_analyzer.hpp"

SemanticAnalyzer::SemanticAnalyzer() : errors(false) {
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

bool SemanticAnalyzer::validate(FunctionAST* func_ast) {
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
}