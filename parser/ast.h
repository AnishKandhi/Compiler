#pragma once


#include <string>
#include <iostream>
#include <vector>
using namespace std;

struct Expr
{
    virtual ~Expr() = default;
    Expr* left;
    char op;
    Expr* right;

    Expr(Expr* left, char op, Expr* right)
    {
        this->left = left;
        this->op = op;
        this->right = right;
    }

    Expr()
    {
        left = nullptr;
        op = '\0';
        right = nullptr;
    }

};

struct NumberNode : Expr
{

    int value;
    NumberNode(int value) : Expr(nullptr, '\0', nullptr)
    {
        this->value = value;
    }

};

struct BinaryNode : Expr
{
    

    BinaryNode(Expr* left, char op, Expr* right) : Expr(left, op, right)
    {}

};

struct VariableNode : Expr
{
    string name;
    VariableNode(string name) : Expr(nullptr, '\0', nullptr)
    {
        this->name = name;
    }
};

struct BoolNode : Expr
{
    Expr* left;
    string op;
    Expr* right;
    BoolNode(Expr* left, string op, Expr* right)
    {
        this->left = left;
        this->op = op;
        this->right = right;
    }
};

struct Statement
{
    virtual ~Statement() = default;
};

struct LetStatement : Statement
{
    string var;
    Expr* expr;
    LetStatement(string var, Expr* expr)
    {
        this->var = var;
        this->expr = expr;
    }
};

struct AssignStatement : Statement
{
    string var;
    Expr* expr;
    AssignStatement(string var, Expr* expr)
    {
        this->var = var;
        this->expr = expr;
    }
};

struct IfStatement : Statement
{
    BoolNode* condition;
    vector<Statement*> body;
    vector<Statement*> elseBody;

    IfStatement(BoolNode* condition, vector<Statement*> body, vector<Statement*> e)
    {
        this->condition = condition;
        this->body = body;
        this->elseBody = e;
    }
};

struct LoopStatement : Statement
{
    BoolNode* condition;
    vector<Statement*> body;

    LoopStatement(BoolNode* condition, vector<Statement*> body)
    {
        this->condition = condition;
        this->body = body;
    }
};

struct PrintStatement : Statement
{
    Expr* expr;

    PrintStatement(Expr* expr) {
        this->expr = expr;
    }
};

