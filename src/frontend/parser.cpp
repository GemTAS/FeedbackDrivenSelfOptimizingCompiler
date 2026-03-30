#include "parser.h"

Parser::Parser(const std::vector<Token>& tokens) : tokens(tokens), pos(0) {}

Token Parser::peek() {
    if (pos >= tokens.size()) return tokens.back();
    return tokens[pos];
}

Token Parser::get() {
    if (pos >= tokens.size()) return tokens.back();
    return tokens[pos++];
}

bool Parser::match(TokenType t) {
    if (peek().type == t) {
        get();
        return true;
    }
    return false;
}

std::vector<Stmt*> Parser::parseProgram() {
    std::vector<Stmt*> stmts;
    while (peek().type != TokenType::END) {
        stmts.push_back(parseStatement());
    }
    return stmts;
}

Stmt* Parser::parseStatement() {
    if (peek().type == TokenType::LET) {
        return parseLet();
    } else if (peek().type == TokenType::IDENTIFIER) {
        return parseAssign();
    } else if (peek().type == TokenType::PRINT) {
        return parsePrint();
    } else if (peek().type == TokenType::WHILE) {
        return parseWhile();
    }
    // Handle error or unknown statement
    get(); // Skip unknown token
    return nullptr;
}

Stmt* Parser::parseLet() {
    match(TokenType::LET);
    std::string name = get().value;
    match(TokenType::ASSIGN);
    Expr* value = parseExpr();
    return new LetStmt(name, value);
}

Stmt* Parser::parseAssign() {
    std::string name = get().value;
    match(TokenType::ASSIGN);
    Expr* value = parseExpr();
    return new AssignStmt(name, value);
}

Stmt* Parser::parsePrint() {
    match(TokenType::PRINT);
    Expr* value = parseExpr();
    return new PrintStmt(value);
}

Stmt* Parser::parseWhile() {
    match(TokenType::WHILE);
    Expr* condition = parseComparison();
    match(TokenType::LBRACE);
    std::vector<Stmt*> body;
    while (peek().type != TokenType::RBRACE && peek().type != TokenType::END) {
        body.push_back(parseStatement());
    }
    match(TokenType::RBRACE);
    return new WhileStmt(condition, body);
}

Expr* Parser::parseComparison() {
    Expr* left = parseExpr();
    if (peek().type == TokenType::LT) {
        std::string op = get().value;
        Expr* right = parseExpr();
        return new BinaryExpr(op, left, right);
    }
    if (peek().type == TokenType::EQ) {
        std::string op = get().value;
        Expr* right = parseExpr();
        return new BinaryExpr(op, left, right);
    }
    return left;
}

Expr* Parser::parseExpr() {
    Expr* left = parseTerm();
    while (peek().type == TokenType::PLUS || peek().type == TokenType::MINUS) {
        std::string op = get().value;
        Expr* right = parseTerm();
        left = new BinaryExpr(op, left, right);
    }
    return left;
}

Expr* Parser::parseTerm() {
    Expr* left = parseFactor();
    while (peek().type == TokenType::MUL || peek().type == TokenType::DIV) {
        std::string op = get().value;
        Expr* right = parseFactor();
        left = new BinaryExpr(op, left, right);
    }
    return left;
}

Expr* Parser::parseFactor() {
    if (peek().type == TokenType::NUMBER) {
        int val = std::stoi(get().value);
        return new NumberExpr(val);
    } else if (peek().type == TokenType::IDENTIFIER) {
        return new VarExpr(get().value);
    }
    // Handle error
    get();
    return new NumberExpr(0);
}
