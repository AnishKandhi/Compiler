#pragma once

#include "../lexer/lexer.h"
#include "ast.h"
#include <vector>
#include <string>
#include <iostream>
using namespace std;

class Parser
{
private:
    vector<Token> tokens;

    int pos;

    Token next();

    Expr *parseFactor();

    Expr* parseTerm();

    BoolNode* parseBoolExp();

    BoolNode* parseCompAnd();

    void parseElseStatement();
public:
    Parser(const vector<Token> tokens);

    Expr* parseExpression();

    LetStatement* parseStatement();
    AssignStatement* parseAssignment();

    BoolNode* parseComparison();

    IfStatement* parseIfStatement();

    Statement* parseLoop();

    Statement* parseLine();

    PrintStatement* parsePrint();
    Token peek();

};