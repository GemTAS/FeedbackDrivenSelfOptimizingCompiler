#include "lexer.h"
#include <cctype>

Lexer::Lexer(const string& src) : source(src), pos(0) {}

char Lexer::peek() {
    if (pos >= source.length()) return '\0';
    return source[pos];
}

char Lexer::get() {
    if (pos >= source.length()) return '\0';
    return source[pos++];
}

void Lexer::skipWhitespace() {
    while (pos < source.length() && isspace(source[pos])) {
        pos++;
    }
}

vector<Token> Lexer::tokenize() {
    vector<Token> tokens;
    
    while (pos < source.length()) {
        skipWhitespace();
        char c = peek();
        if (c == '\0') break;

        if (isalpha(c)) {
            string ident;
            while (isalnum(peek())) {
                ident += get();
            }
            if (ident == "let") {
                tokens.push_back({TokenType::LET, ident});
            } else if (ident == "print") {
                tokens.push_back({TokenType::PRINT, ident});
            } else if (ident == "while") {
                tokens.push_back({TokenType::WHILE, ident});
            } else {
                tokens.push_back({TokenType::IDENTIFIER, ident});
            }
        } else if (isdigit(c)) {
            string num;
            while (isdigit(peek())) {
                num += get();
            }
            tokens.push_back({TokenType::NUMBER, num});
        } else {
            char op = get();
            switch (op) {
                case '+': tokens.push_back({TokenType::PLUS, "+"}); break;
                case '-': tokens.push_back({TokenType::MINUS, "-"}); break;
                case '*': tokens.push_back({TokenType::MUL, "*"}); break;
                case '/': tokens.push_back({TokenType::DIV, "/"}); break;
                case '=': 
                    if (peek() == '=') {
                        get();
                        tokens.push_back({TokenType::EQ, "=="});
                    } else {
                        tokens.push_back({TokenType::ASSIGN, "="});
                    }
                    break;
                case ';': tokens.push_back({TokenType::SEMICOLON, ";"}); break;
                case '<': tokens.push_back({TokenType::LT, "<"}); break;
                case '{': tokens.push_back({TokenType::LBRACE, "{"}); break;
                case '}': tokens.push_back({TokenType::RBRACE, "}"}); break;
                default: 
                    // Skip unknown characters or handle errors
                    break;
            }
        }
    }
    tokens.push_back({TokenType::END, "EOF"});
    return tokens;
}
