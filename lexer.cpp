#include "lexer.hpp"

Lexer::Lexer(std::string source) : src(std::move(source)), pos(0), line(1) {
    keywords = {
        {"int", TokenType::KWINT},
        {"void", TokenType::KWVOID},
        {"print", TokenType::KWPRINT},
        {"return", TokenType::KWRETURN},
        {"if", TokenType::KWIF},
        {"elif", TokenType::KWELIF},
        {"else", TokenType::KWELSE},
        {"end", TokenType::KWEND},
        {"for", TokenType::KWFOR}
    };
}

char Lexer::peek() const {
    if(pos >= src.length()) return '\0';
    return src[pos];
}

char Lexer::peekNext() const {
    if(pos >= src.length()-1) return '\0';
    return src[pos+1];
}

char Lexer::advance() {
    if(pos >= src.length()) return '\0';
    char current = src[pos++];
    if(current == '\n') line++;
    return current;
}

void Lexer::tokenize(TokenArray& tokens) {
    char current = '\0';
    while((current = peek()) != '\0'){
        if(current == ' ' || current == '\t' || current == '\r'){
            advance();
            continue;
        }

        else if(current == '\n'){
            tokens.push(Token(TokenType::NEWLINE, "<-|", line));
            advance();
            continue;
        }

        else if(current == '-' && peekNext() == '>'){
            advance();
            advance();
            tokens.push(Token(TokenType::ARROW, "->", line));
        }

        else if(current == '=' && peekNext() == '='){
            advance();
            advance();
            tokens.push(Token(TokenType::KWEQUAL, "==", line));
        }

        else if(current == '<' && peekNext() == '='){
            advance();
            advance();
            tokens.push(Token(TokenType::KWLET, "<=", line));
        }

        else if(current == '>' && peekNext() == '='){
            advance();
            advance();
            tokens.push(Token(TokenType::KWGET, ">=", line));
        }

        else if(current == '!' && peekNext() == '='){
            advance();
            advance();
            tokens.push(Token(TokenType::KWNEQUAL, "!=", line));
        }

        else if(current == '>'){
            tokens.push(Token(TokenType::KWGT, ">", line));
            advance();
            continue;
        }

        else if(current == '<'){
            tokens.push(Token(TokenType::KWLT, "<", line));
            advance();
            continue;
        }

        else if(current == ':'){
            tokens.push(Token(TokenType::COLON, ":", line));
            advance();
            continue;
        }

        else if(current == '='){
            tokens.push(Token(TokenType::ASSIGN, "=", line));
            advance();
            continue;
        }

        else if(current == '('){
            tokens.push(Token(TokenType::LPAREN, "(", line));
            advance();
            continue;
        }

        else if(current == ')'){
            tokens.push(Token(TokenType::RPAREN, ")", line));
            advance();
            continue;
        }

        else if(current == ','){
            tokens.push(Token(TokenType::COMMA, ",", line));
            advance();
            continue;
        }

        else if(current == '+'){
            tokens.push(Token(TokenType::PLUS, "+", line));
            advance();
            continue;
        }

        else if(current == '-'){
            tokens.push(Token(TokenType::MINUS, "-", line));
            advance();
            continue;
        }
        
        else if(current == '*'){
            tokens.push(Token(TokenType::STAR, "*", line));
            advance();
            continue;
        }

        else if(current == '/'){
            tokens.push(Token(TokenType::FWDSLASH, "/", line));
            advance();
            continue;
        }

        else if(std::isalpha(current) || current == '_'){
            std::string buffer = "";
            while(std::isalnum(peek()) || peek() == '_'){
                buffer += advance();
            }

            const auto& it = keywords.find(buffer);
            if(it != keywords.end()){
                tokens.push(Token(it->second, buffer, line));
            }
            else{
                tokens.push(Token(TokenType::IDENTIFIER, buffer, line));
            }
            continue;
        }

        else if(std::isdigit(current)) {
            std::string buffer = "";
            while(std::isdigit(peek())) {
                buffer += advance();
            }
            tokens.push(Token(TokenType::NUMBER, buffer, line));
            continue;
        }

        else{
            tokens.push(Token(TokenType::UNKNOWN, "?", line));
            advance();
        }
    }
    tokens.push(Token(TokenType::EOF_TOKEN, "EOF", line));
}