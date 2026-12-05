
#include "semantic.h"

string SemanticAnalyzer::analyzeExpr(Expr* e)
{

    // cout << typeid(*e).name() << endl;
    if (dynamic_cast<NumberNode*>(e))
    {
        return "int";
    }
    else if (dynamic_cast<VariableNode*>(e))
    {
        VariableNode* var = dynamic_cast<VariableNode*>(e);
        if (symbols.find(var->name) == symbols.end())
        {
            throw runtime_error("Variable not defined: " + var->name);
        }

        return symbols[var->name];
    }
    else if (dynamic_cast<BinaryNode*>(e))
    {
        BinaryNode* expr = dynamic_cast<BinaryNode*>(e);
        string left = analyzeExpr(expr->left);
        string right = analyzeExpr(expr->right);
        if (left != "int" || right != "int")
        {
            throw runtime_error("Arithmetic operators require integers.");
        }

        return "int";
    }

    else if (dynamic_cast<BoolNode*>(e))
    {
        BoolNode* b = dynamic_cast<BoolNode*>(e);
        if (b->op == "&&" || b->op == "||")
        {
            if (analyzeExpr(b->left) != "bool" || analyzeExpr(b->right) != "bool")
            {
                throw runtime_error("Logical operators require boolean expressions.");
            }
            
            return "bool";
        }

        analyzeExpr(b->left);
        analyzeExpr(b->right);

        return "bool";
    }
    cout << typeid(*e).name() << endl;
    throw runtime_error("unknown expression");
}


void SemanticAnalyzer::analyze(Statement* s)
{
    if (dynamic_cast<LetStatement*>(s))
    {
        LetStatement* st = dynamic_cast<LetStatement*>(s);
        if (symbols.find(st->var) != symbols.end()) 
            throw runtime_error("Variable already exists: " + st->var);
        symbols[st->var] = analyzeExpr(st->expr);
    }

    if (IfStatement* st = dynamic_cast<IfStatement*>(s))
    {
        if (!(analyzeExpr(st->condition) == "bool"))
        {
            throw runtime_error("If condition must be boolean");
        }

        for (Statement* line : st->body)
        {
            analyze(line);
        }
        for (Statement* line : st->elseBody)
        {
            analyze(line);
        }
        
    }

    else if (AssignStatement* st = dynamic_cast<AssignStatement*>(s))
    {
        if (!symbols.count(st->var))
        {
            throw runtime_error("Variable not defined: " + st->var);
        }

        string t = analyzeExpr(st->expr);

        if (t != symbols[st->var])
        {
            throw runtime_error("Type mismatch in assignment for variable: " + st->var);
        }
    }

    if (LoopStatement* st = dynamic_cast<LoopStatement*>(s))
    {
        if (!(analyzeExpr(st->condition) == "bool"))
        {
            throw runtime_error("Loop condition must be boolean");
        }
        for (Statement* line : st->body)
        {
            analyze(line);
        }    
    }
}

