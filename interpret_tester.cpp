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

    if(argc != 2){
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
    FunctionAST* astRoot = parser.parseFunc();

    if(!astRoot){
        std::cerr << "Error: Compilation halted due to parsing errors.\n";
        return EXIT_FAILURE;
    }

    std::cout << "Note: Parsing complete.\n\n";
    

    SemanticAnalyzer analyzer;
    if(analyzer.validate(astRoot)){
        Interpreter interpreter;

        int result = interpreter.interpret(astRoot);
        std::cout << "Function returned: " << result << "\n";
    }
    else{
        std::cerr << "Error: Errors found while compiling!\n";
        return EXIT_FAILURE;
    }
 
    return EXIT_SUCCESS;
}