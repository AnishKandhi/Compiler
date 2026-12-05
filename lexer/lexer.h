#pragma once

#include <string>
#include <vector>
using namespace std;

enum class TokenType {
    LET,
    IDENT,
    NUMBER,
    PLUS,
    MINUS,
    STAR,
    SLASH,
    EQUAL,
    SEMICOLON,
    LPAREN,
    RPAREN,
    LBRACK,
    RBRACK,
    COMP,
    LOG,
    IF,
    ELSE,
    WHILE,
    PRINT,
    END,
};


struct Token
{
    TokenType type;
    string value;
};

vector<Token> tokenize(const string& input);