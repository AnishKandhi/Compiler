
#include "bytecode.h"
#include "../interpreter/interpreter.h"
#include <iostream>
using namespace std;
uint32_t Bytecode::encode(OpCode op, uint8_t dest, uint8_t src1, uint8_t src2)
{
    return static_cast<int>(op) << 24 | dest << 16 | src1 << 8 | src2;
}

int Bytecode::generateExpr(Expr* e)
{
    if (NumberNode* num = dynamic_cast<NumberNode*>(e))
    {
        int reg = nextRegister;

        code.push_back(encode(OpCode::LOAD_CONST, reg, num->value, 0));

        nextRegister++;

        return reg;
    }

    else if (VariableNode* var = dynamic_cast<VariableNode*>(e))
    {
        int val = regs[var->name];
        return val;
    }
    else if (BinaryNode* expr = dynamic_cast<BinaryNode*>(e))
    {
        int reg1 = generateExpr(expr->left);
        int reg2 = generateExpr(expr->right);
        int dest = nextRegister++;
        OpCode op;
        switch (expr->op)
        {
            case '+':
                op = OpCode::ADD;
                break;
            case '-':
                op = OpCode::SUB;
                break;
            case '*':
                op = OpCode::MUL;
                break;
            case '/':
                op = OpCode::DIV;
                break;
            default:
                throw runtime_error("Unknown binary operator");
        }
        code.push_back(encode(op, dest, reg1, reg2));

        return dest;
    }

    else if (BoolNode* b = dynamic_cast<BoolNode*>(e))
    {
        int reg1 = generateExpr(b->left);
        int reg2 = generateExpr(b->right);
        int reg = nextRegister++;
        OpCode op;
        string s = b->op;
        
        if (b->op == "==")
            op = OpCode::EQ;
        else if (b->op == "!=")
            op = OpCode::NE;
        else if (b->op == "<")
            op = OpCode::LT;
        else if (b->op == "<=")
            op = OpCode::LE;
        else if (b->op == ">")
            op = OpCode::GT;
        else if (b->op == ">=")
            op = OpCode::GE;
        else if (b->op == "&&")
            op = OpCode::AND;
        else if(b->op == "||")
            op = OpCode::OR;
        else 
            throw runtime_error("Unknown comparison operator");
        
        code.push_back(encode(op, reg, reg1, reg2));
        return reg;
    }

    throw runtime_error("Unknown expression");
}

void Bytecode::generateStatement(Statement* s)
{
    if (LetStatement* let = dynamic_cast<LetStatement*>(s))
    {
        int reg = generateExpr(let->expr);
        if (regs.find(let->var) == regs.end())
        {
            regs[let->var] = reg;
        }
    }

    else if (AssignStatement* let = dynamic_cast<AssignStatement*>(s))
    {
        int reg = generateExpr(let->expr);
    
        
        code.push_back(encode(OpCode::MOV, regs[let->var], reg, 0));
        
    }  

    else if (IfStatement* i = dynamic_cast<IfStatement*>(s))
    {
        
        int cond = generateExpr(i->condition);
        int jump = emit(encode(OpCode::JMP_FALSE, cond, 0, 0));
        

        for (Statement* st : i->body)
        {
            generateStatement(st);
        }

        int jump2 = emit(encode(OpCode::JMP, 0, 0, 0));

        int end = code.size();

        code[jump] = encode(OpCode::JMP_FALSE, cond, end, 0);

        if (i->elseBody.size() > 0)
        {
            for (Statement* st : i->elseBody)
            {
                generateStatement(st);
            }
        }

        code[jump2] = encode(OpCode::JMP, code.size(), 0, 0);
    }

    else if (dynamic_cast<LoopStatement*>(s))
    {
        LoopStatement* loop = dynamic_cast<LoopStatement*>(s);
        int start = code.size();
        int cond = generateExpr(loop->condition);
        int jump = emit(encode(OpCode::JMP_FALSE, cond, 0, 0));
        for (Statement* st : loop->body)
        {
            generateStatement(st);
        }
        

        code.push_back(encode(OpCode::JMP, start, 0, 0));
        int end = code.size();
        code[jump] = encode(OpCode::JMP_FALSE, cond, end, 0);
    }

    else if (PrintStatement* p = dynamic_cast<PrintStatement*>(s))
    {
        int reg = generateExpr(p->expr);
        code.push_back(encode(OpCode::PRINT, reg, 0, 0));
    }
}

