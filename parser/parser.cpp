#include "parser.h"
#include <iostream>
#include "../interpreter/interpreter.h"
using namespace std;


Parser::Parser(vector<Token> tokens) {
    this->tokens = tokens;
    this->pos = 0;
};

Token Parser::peek()
{
    return tokens[pos];
}

Token Parser::next()
{
    return tokens[pos++];
}

Expr* Parser::parseFactor()
{
    Token t = next();
    if (t.type == TokenType::NUMBER) {
        return new NumberNode(stoi(t.value));
    }
    else if (t.type == TokenType::IDENT) {
        // if (Interpreter::vars.find(t.value) == Interpreter::vars.end()) {
        //     throw runtime_error("Variable not defined: " + t.value);
        // }
        return new VariableNode(t.value);
    }
    else if (t.type == TokenType::LPAREN) {
        Expr* expr = parseExpression();
        if (peek().type != TokenType::RPAREN && peek().type != TokenType::COMP
    && peek().type != TokenType::LOG) {
            throw runtime_error("Expected ')'");
        }
        else if (peek().type == TokenType::RPAREN) {
            next();
        }
        
        return expr;
    }
    else
    {
        throw runtime_error("Unexpected token: " + t.value);
    }
}

Expr* Parser::parseTerm()
{
    Expr* left = parseFactor();

    while (peek().type == TokenType::STAR || peek().type == TokenType::SLASH) {
        char op = next().value[0];
        Expr* right = parseFactor();
        left = new BinaryNode(left, op, right);
    }

    return left;
}

Expr* Parser::parseExpression()
{
    Expr* left = parseTerm();

    while (peek().type == TokenType::PLUS || peek().type == TokenType::MINUS) {
        char op = next().value[0];
        Expr* right = parseTerm();
        left = new BinaryNode(left, op, right);
    }

    return left;
}

LetStatement* Parser::parseStatement() 
{
    if (peek().type == TokenType::LET) { 
        next(); 
    }
    // else if (peek().type == TokenType::IDENT) {
    //     if (Interpreter::vars.find(peek().value) == Interpreter::vars.end()) {
    //         throw runtime_error("Variable not defined: " + peek().value);
    //     }
    // }

    Token name = next();
    if (name.type != TokenType::IDENT) {
        throw runtime_error("Expected identifier after 'let'");
    }

    string var = name.value;
    LetStatement* s = new LetStatement(var, nullptr);

    if (next().type != TokenType::EQUAL) {
        throw runtime_error("Expected '=' after identifier");
    }

    Expr* expr = parseExpression();
    s->expr = expr;
    if (next().type != TokenType::SEMICOLON) {
        throw runtime_error("Expected ';' at the end of statement");
    }

    //Interpreter::vars[var] = Interpreter::inOrder(expr);
    return s; 
}

AssignStatement* Parser::parseAssignment() 
{
    if (peek().type == TokenType::LET) { 
        next(); 
    }
    // else if (peek().type == TokenType::IDENT) {
    //     if (Interpreter::vars.find(peek().value) == Interpreter::vars.end()) {
    //         throw runtime_error("Variable not defined: " + peek().value);
    //     }
    // }

    Token name = next();
    if (name.type != TokenType::IDENT) {
        throw runtime_error("Expected identifier after 'let'");
    }

    string var = name.value;
    AssignStatement* s = new AssignStatement(var, nullptr);

    if (next().type != TokenType::EQUAL) {
        throw runtime_error("Expected '=' after identifier");
    }

    Expr* expr = parseExpression();
    s->expr = expr;
    if (next().type != TokenType::SEMICOLON) {
        throw runtime_error("Expected ';' at the end of statement");
    }

    //Interpreter::vars[var] = Interpreter::inOrder(expr);
    return s; 
}

BoolNode* Parser::parseBoolExp()
{
    if (peek().type == TokenType::LPAREN) {
        next(); 
        BoolNode* i = parseComparison();
        if (next().type != TokenType::RPAREN) {
            throw runtime_error("Expected ')'");
        }
        return i;
    }

    Expr* left = parseExpression();
    if (peek().type == TokenType::COMP) {
        string op = next().value;
        Expr* right = parseExpression();
        return new BoolNode(left, op, right);
    }



    throw runtime_error("Expected comparison or logical operator" + peek().value);
}

BoolNode* Parser::parseCompAnd()
{
    BoolNode* left = parseBoolExp();

    while (peek().value == "&&") { //&&
        string op = next().value;
        BoolNode* right = parseBoolExp();
        left = new BoolNode(left, op, right);
    }

    return left;
}


BoolNode* Parser::parseComparison()
{
    BoolNode* left = parseCompAnd();

    while (peek().value == "||") {   
        string op = next().value;
        BoolNode* right = parseCompAnd();
        left = new BoolNode(left, op, right);
    }

    return left;
}
IfStatement* Parser::parseIfStatement()
{
    if (peek().type != TokenType::IF) {
        throw runtime_error("Expected 'if' at the beginning of if statement");
    }

    next(); 

    if (peek().type != TokenType::LPAREN) {
        throw runtime_error("Expected '(' after 'if'");
    }
    next();

    BoolNode* condition = parseComparison();
    if (next().type != TokenType::RPAREN) {
        throw runtime_error("Expected ')' at the end if condition");
    }

    if (peek().type != TokenType::LBRACK) {
        throw runtime_error("Expected '{' at opening of if statement");
    }
    next();

 
    
    vector<Statement*> body;
    vector<Statement*> elseBody; 
    while (peek().type != TokenType::RBRACK) {
        body.push_back(parseLine());   
        if (peek().type == TokenType::END) {
            throw runtime_error("Expected '}' closing tag of if statement");
        }
    }

    if (next().type != TokenType::RBRACK) {
        throw runtime_error("Expected '}' closing tag of if statement");
    }

    if (peek().type == TokenType::ELSE) {
        next(); 
        if (peek().type != TokenType::LBRACK) {
            throw runtime_error("Expected '{' at opening of else statement");
        }
        next();
        while (peek().type != TokenType::RBRACK) {
            elseBody.push_back(parseLine());
            if (peek().type == TokenType::END) {
                throw runtime_error("Expected '}' closing tag of else statement");
            }
        }
        if (next().type != TokenType::RBRACK) {
            throw runtime_error("Expected '}' closing tag of else statement");
        }
    }

    return new IfStatement(condition, body, elseBody);

}

Statement* Parser::parseLoop()
{
    if (peek().type != TokenType::WHILE) {
        throw runtime_error("Expected 'while' at the beginning of loop statement");
    }

    next(); 

    if (peek().type != TokenType::LPAREN) {
        throw runtime_error("Expected '(' after 'while'");
    }
    next();

    BoolNode* condition = parseComparison();
    if (next().type != TokenType::RPAREN) {
        throw runtime_error("Expected ')' at the end of condition");
    }

    if (peek().type != TokenType::LBRACK) {
        throw runtime_error("Expected '{' at opening of loop statement");
    }
    next();
    // if (!Interpreter::inOrderComp(condition)) {
    //     parseStatement2();
    //     if (next().type != TokenType::RBRACK) {
    //         throw runtime_error("Expected '}' closing tag of loop statement");
    //     }
    // }
   
    vector<Statement*> body;
    while (peek().type != TokenType::RBRACK) {
        body.push_back(parseLine());
        if (peek().type == TokenType::END) {
            throw runtime_error("Expected '}' closing tag of loop statement");
        }
    }
    next();

    return new LoopStatement(condition, body);
}

PrintStatement* Parser::parsePrint()
{
    next();
    if (peek().type != TokenType::LPAREN)
    {
        throw runtime_error("Unexpected expression starter token");
    }

    next();
    Expr* e = parseExpression();
    if (next().type != TokenType::RPAREN)
    {
        throw runtime_error("Unexpected expression starter token");
    }

    if (next().type != TokenType::SEMICOLON) {
        throw runtime_error("Expected ';' at the end of statement");
    }

    return new PrintStatement(e);

}

Statement* Parser::parseLine()
{
    if (peek().type == TokenType::LET) {
        return parseStatement();
    }
    else if (peek().type == TokenType::IDENT)
    {
        return parseAssignment();
    }
    else if (peek().type == TokenType::IF) {
        return parseIfStatement();
    }
    else if (peek().type == TokenType::WHILE) {
        return parseLoop();
    }
    else if (peek().type == TokenType::PRINT)
    {
        return parsePrint();
    }
    else {
        throw runtime_error("Unexpected expression starter token: " + peek().value);
    }
}

