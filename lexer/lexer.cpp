#include "lexer.h"
#include <cctype>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

vector<Token> tokenize(const string& input) 
{
    vector<Token> tokens;
    int i = 0;

    while (i < input.length()) {
        char curr = input[i];

        if (curr == ' ') {
            ++i;
            continue;
        }

        if (isalpha(curr)) {
            string ident;
            while (i < input.length() && isalnum(input[i])) {
                ident += input[i]; i++;
            }

            if (ident == "let") {
                tokens.push_back({TokenType::LET, ident});
            }
            else if (ident == "if") {
                tokens.push_back({TokenType::IF, ident});
            }
            else if (ident == "else")
            {
                tokens.push_back({TokenType::ELSE, ident});
            }
            else if (ident == "while")
            {
                tokens.push_back({TokenType::WHILE, ident});
            }
            else if (ident == "print")
            {
                tokens.push_back({TokenType::PRINT, ident});
            }
            else {
                tokens.push_back({TokenType::IDENT, ident});
            }
            continue;
        }

        if (isdigit(curr)) {
            string number;
            while (i < input.length() && isdigit(input[i])) {
                number += input[i++];
            }
            tokens.push_back({TokenType::NUMBER, number});
            continue;
        }

        
        if (i + 1 < input.length()) {
            string two = string() + input[i] + input[i + 1];

            if (two == ">=" || two == "<=" || two == "!=" || two == "==") {
                tokens.push_back({TokenType::COMP, two});
                i += 2;
                continue;
            }
            else if (two == "&&" || two == "||") {
                tokens.push_back({TokenType::LOG, two});
                i += 2;
                continue;
            }
        }

        switch (curr) {
            case '+':
                tokens.push_back({TokenType::PLUS, "+"});
                break;
            case '-':
                tokens.push_back({TokenType::MINUS, "-"});
                break;
            case '*':
                tokens.push_back({TokenType::STAR, "*"});
                break;
            case '/':
                tokens.push_back({TokenType::SLASH, "/"});
                break;
            case '=':
                tokens.push_back({TokenType::EQUAL, "="});
                break;
            case '>':
                tokens.push_back({TokenType::COMP, ">"});
                break;
            case '<':
                tokens.push_back({TokenType::COMP, "<"});
                break;
            case ';':
                tokens.push_back({TokenType::SEMICOLON, ";"});
                break;
            case '(':
                tokens.push_back({TokenType::LPAREN, "("});
                break;
            case ')':
                tokens.push_back({TokenType::RPAREN, ")"});
                break;
            case '}':
                tokens.push_back({TokenType::RBRACK, "}"});
                break;
            case '{':
                tokens.push_back({TokenType::LBRACK, "{"});
                break;
            default:
                cerr << "Unknown character: " << curr << endl;
                break;
        }

        ++i;
    }

    tokens.push_back({TokenType::END, ""});
    return tokens;
}