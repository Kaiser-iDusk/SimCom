#include <iostream>
#include "ast.hpp"

void printIndent(int indent) {
    for(int i = 0; i< indent; i++) std::cout << "   ";
}

static void printExpr(const ExpressionNode* expr, int indent) {
    if(!expr) return;
    printIndent(indent);
    
    if(expr->type == ASTNodeType::BIN_OP_EXPR) {
        auto* bin_op = static_cast<const BinaryOpNode*> (expr);
        printIndent(indent);
        std::cout << "[[ BinaryOp ]]: " << bin_op->op << "\n";

        printExpr(bin_op->left, indent+1);
        printExpr(bin_op->right, indent+1);
    }
    else if(expr->type == ASTNodeType::FUNC_CALL) {
        auto* fcall = static_cast<const FuncCallNode*> (expr);
        
        printIndent(indent);
        std::cout << "[[ FunctionCall ]]: " << fcall->func_name << "\n";

        printIndent(indent+1);
        std::cout << "Arguments: \n";

        for(size_t i = 0; i< fcall->arg_cnt; i++){
            printExpr(fcall->args[i], indent+2);
        }
    }
    else if(expr->type == ASTNodeType::NUM_EXPR) {
        auto* num = static_cast<const NumberNode*> (expr);
        std::cout << "[[ NumberLiteral ]]: " << num->value << "\n";
    }
    else if(expr->type == ASTNodeType::IDF_EXPR){
        auto* id = static_cast<const IdentifierNode*> (expr);
        std::cout << "[[ IdentifierAccess ]]: " << id->name << "\n";
    }
    else{
        std::cerr << "Error: Un-identified expression.\n";
    }
}

static void printStmt(const StatementNode* stmt, int indent) {
    if(!stmt) return;
    
    if(stmt->type == ASTNodeType::VAR_DECL){
        auto* decl = static_cast<const VarDeclNode*> (stmt);
        printIndent(indent);
        std::cout << "[[ VariableDeclaration ]]: (" << decl->d_type << " " << decl->var_name << ")\n";
        printExpr(decl->initializer, indent+1);
    }

    else if(stmt->type == ASTNodeType::RTN_STMNT){
        auto* ret = static_cast<const ReturnNode*> (stmt);
        printIndent(indent);
        std::cout << "[[ ReturnStatement ]]:\n";
        printExpr(ret->expression, indent+1);
    }

    else if(stmt->type == ASTNodeType::FOR_LOOP){
        auto* loop = static_cast<const ForLoopNode*> (stmt);
        printIndent(indent);
        std::cout << "[[ ForLoop ]]: (Iterator: " << loop->iter << ")\n";

        printIndent(indent+1);
        std::cout << "Start:\n";
        printExpr(loop->start, indent+2);

        printIndent(indent+1);
        std::cout << "Step:\n";
        printExpr(loop->step, indent+2);

        printIndent(indent+1);
        std::cout << "End:\n";
        printExpr(loop->end, indent+2);

        printIndent(indent+1); 
        std::cout << "LoopBody:\n";

        for(size_t i = 0; i< loop->body_size; i++){
            printStmt(loop->body[i], indent+2);
        }
    }

    else if(stmt->type == ASTNodeType::ASSIGN_STMT){
        auto* assign = static_cast<const AssignStmtNode*> (stmt);
        printIndent(indent);
        std::cout << "[[ VarAssignment ]]:\n";

        printIndent(indent+1);
        std::cout << "VarName: " << assign->var_name << "\n";
        
        printIndent(indent+1);
        std::cout << "Expression: \n";
        printExpr(assign->value, indent+2);
    }

    else if(stmt->type == ASTNodeType::PRINT_STMT){
        auto* print = static_cast<const PrintNode*> (stmt);
        printIndent(indent);

        std::cout << "[[ Print ]]: \n";
        printExpr(print->value, indent+2);
    }

    else if(stmt->type == ASTNodeType::COND_STMT){
        auto* cond = static_cast<const ConditionalNode*> (stmt);
        printIndent(indent);

        std::cout << "[[ Conditional ]]: (Condition: ";
        printExpr(cond->condition, 0);
        std::cout << ")\n";

        printIndent(indent+1);
        std::cout << "Statements: \n";
        for(size_t i = 0; i< cond->body_size; i++){
            printStmt(cond->cond_body[i], indent+2);
        }

        if(cond->next_cond_body != nullptr){
            printIndent(indent+1);
            std::cout << "Else Statements: \n";
            for(size_t i = 0; i< cond->next_body_size; i++){
                printStmt(cond->next_cond_body[i], indent+2);
            }
        }
    }

    else{
        std::cerr << "Error: Un-identified statement.\n";
    }
}

void FunctionAST::print(int indent) const {
    printIndent(indent);
    std::string return_type = (ret_type == DataType::INT) ? "int" : "void";
    std::cout << "[[ FunctionRoot ]]:" << name << " (ReturnType: " << return_type << ")\n";

    printIndent(indent+1);
    std::cout << "Arguments:\n";

    if(param_count == 0) std::cout << "None\n";
    else{
        for(size_t i = 0; i< param_count; i++){
            std::cout << "(Type: " << param_types[i] << ") ArgName: " << param_names[i];
            if(i < param_count-1) std::cout << ", "; 
        }
        std::cout << "\n";
    }

    printIndent(indent+1);
    std::cout << "Statements:\n";

    for(size_t i = 0; i< stmnt_count; i++){
        printStmt(statements[i], indent+2);
    }
}

void ProgramNode::print(int indent) const {
    printIndent(indent);
    std::cout << "[[ ProgramRoot ]]:\n";

    for(size_t i = 0; i< func_count; i++){
        functions[i]->print();
    }
}