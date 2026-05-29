#include<iostream>
#include<fstream>
#include<sstream>

#include "token_array.hpp"
#include "lexer.hpp"
#include "parser.hpp"
#include "sem_analyzer.hpp"
#include "interpreter.hpp"

#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1

int main(int argc, char** argv) {
    std::cout << "===== INTERPRETER TESTER =====\n";

    if(argc < 2){
        std::cerr << "Error: No file name arg provided.\n";
        std::cerr << "Note: Usage ./<program> <file name>\n";
        return EXIT_FAILURE;
    }

    const char* filename = argv[1];

    std::ifstream file(filename);

    if(!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << ".\n";
        std::cerr << "Note: Make sure " << filename << " is in the same directory.\n";
        return EXIT_FAILURE;
    }

    std::stringstream ss;
    ss << file.rdbuf();
    std::string src_code = ss.str();

    file.close();

    std::cout << "Note: Source code loaded from " << filename << " successfully.\n";
    std::cout << src_code;
    std::cout << "\n\n";

    Lexer lexer(src_code);
    TokenArray tokens;

    lexer.tokenize(tokens);

    std::cout << "Note: Tokenization complete.\n\n";

    Parser parser(tokens);
    ProgramNode* program = parser.parseProgram();

    if(!program){
        std::cerr << "Error: Compilation halted due to parsing errors.\n";
        return EXIT_FAILURE;
    }

    std::cout << "Note: Parsing complete.\n\n";
    

    SemanticAnalyzer analyzer(program);
    if(analyzer.validate()){
        FunctionRegistry funcReg = analyzer.getFuncReg();
        Interpreter interpreter(funcReg);

        size_t arg_cnt = argc - 2;
        int* args = nullptr;

        if(arg_cnt > 0){
            args = new int[arg_cnt];

            for(size_t i = 0; i< arg_cnt; i++){
                args[i] = std::stoi(argv[i+2]);
            }
        }

        interpreter.interpret(program, args, arg_cnt);
        std::cout << "Function `main` exited with code 0.\n";

        if(args != nullptr) delete[] args;
    }
    else{
        std::cerr << "Error: Errors found while compiling!\n";
        return EXIT_FAILURE;
    }
 
    return EXIT_SUCCESS;
}