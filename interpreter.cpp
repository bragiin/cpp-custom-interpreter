#include <iostream>
#include <string>
#include <cctype>
#include <unordered_map> 

enum class TokenType {
    INTEGER, PLUS, MINUS, MUL, DIV, LPAREN, RPAREN,
    IDENTIFIER, ASSIGN, EOF_TOKEN
};

struct Token {
    TokenType type;
    std::string value;
};

class Lexer {
private:
    std::string text;
    size_t pos;
    char current_char;

public:
    Lexer(const std::string& input_text) {
        text = input_text;
        pos = 0;
        current_char = text.length() > 0 ? text[pos] : '\0';
    }

    void Advance() {
        pos++;
        if (pos < text.length()) { current_char = text[pos]; } 
        else { current_char = '\0'; }
    }

    void SkipWhitespace() {
        while (current_char != '\0' && std::isspace(current_char)) { Advance(); }
    }

    std::string GetInteger() {
        std::string result = "";
        while (current_char != '\0' && std::isdigit(current_char)) {
            result += current_char;
            Advance();
        }
        return result;
    }

    std::string GetIdentifier() {
        std::string result = "";
        while (current_char != '\0' && std::isalnum(current_char)) {
            result += current_char;
            Advance();
        }
        return result;
    }

    Token GetNextToken() {
        while (current_char != '\0') {
            if (std::isspace(current_char)) { SkipWhitespace(); continue; }
            if (std::isdigit(current_char)) { return Token{TokenType::INTEGER, GetInteger()}; }
            if (std::isalpha(current_char)) { return Token{TokenType::IDENTIFIER, GetIdentifier()}; }
            
            if (current_char == '=') { Advance(); return Token{TokenType::ASSIGN, "="}; }
            if (current_char == '+') { Advance(); return Token{TokenType::PLUS, "+"}; }
            if (current_char == '-') { Advance(); return Token{TokenType::MINUS, "-"}; }
            if (current_char == '*') { Advance(); return Token{TokenType::MUL, "*"}; }
            if (current_char == '/') { Advance(); return Token{TokenType::DIV, "/"}; }
            if (current_char == '(') { Advance(); return Token{TokenType::LPAREN, "("}; }
            if (current_char == ')') { Advance(); return Token{TokenType::RPAREN, ")"}; }

            std::cerr << "Syntax Error: Unknown character '" << current_char << "'\n";
            exit(1);
        }
        return Token{TokenType::EOF_TOKEN, ""};
    }
};

class Interpreter {
private:
    Lexer lexer;
    Token current_token;
    
    std::unordered_map<std::string, int>& memory; 

    void Eat(TokenType expected_type) {
        if (current_token.type == expected_type) {
            current_token = lexer.GetNextToken();
        } else {
            std::cerr << "Parsing Error: Unexpected token type!\n";
            exit(1);
        }
    }

public:
    
    Interpreter(const std::string& input_text, std::unordered_map<std::string, int>& mem) 
        : lexer(input_text), memory(mem) {
        current_token = lexer.GetNextToken();
    }

    void Assignment() {
        std::string var_name = current_token.value; 
        Eat(TokenType::IDENTIFIER);                
        Eat(TokenType::ASSIGN);                   
        
        int result = Expr();                        
        
        memory[var_name] = result;                  
    }

    int Factor() {
        Token token = current_token;
        if (token.type == TokenType::INTEGER) {
            Eat(TokenType::INTEGER);
            return std::stoi(token.value);
        } 
        else if (token.type == TokenType::LPAREN) {
            Eat(TokenType::LPAREN);
            int result = Expr();
            Eat(TokenType::RPAREN);
            return result;
        } 
        
        else if (token.type == TokenType::IDENTIFIER) {
            std::string var_name = token.value;
            Eat(TokenType::IDENTIFIER);
            
            if (memory.find(var_name) == memory.end()) {
                std::cerr << "Error: Unknown variable '" << var_name << "'\n";
                return 0; 
            }
            return memory[var_name]; 
        }

        std::cerr << "Parsing Error: Invalid syntax in Factor!\n";
        exit(1);
    }

    int Term() {
        int result = Factor();
        while (current_token.type == TokenType::MUL || current_token.type == TokenType::DIV) {
            Token op = current_token;
            if (op.type == TokenType::MUL) {
                Eat(TokenType::MUL);
                result = result * Factor();
            } else if (op.type == TokenType::DIV) {
                Eat(TokenType::DIV);
                result = result / Factor();
            }
        }
        return result;
    }

    int Expr() {
        int result = Term();
        while (current_token.type == TokenType::PLUS || current_token.type == TokenType::MINUS) {
            Token op = current_token;
            if (op.type == TokenType::PLUS) {
                Eat(TokenType::PLUS);
                result = result + Term();
            } else if (op.type == TokenType::MINUS) {
                Eat(TokenType::MINUS);
                result = result - Term();
            }
        }
        return result;
    }
};

int main() {

    std::unordered_map<std::string, int> global_memory;
    
    std::cout << "--- MyLanguage Console ---\n";
    std::cout << "Type 'exit' to quit.\n\n";

    while (true) {
        std::cout << ">> ";
        std::string input;
        std::getline(std::cin, input);

        if (input == "exit") break;
        if (input.empty()) continue;

        Interpreter interpreter(input, global_memory);

        if (input.find('=') != std::string::npos) {
            interpreter.Assignment();
        } 
        else {
            int result = interpreter.Expr();
            std::cout << result << "\n";
        }
    }

    return 0;
}