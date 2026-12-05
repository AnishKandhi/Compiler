#pragma once

#include <vector>
#include <cstdint>
#include <unordered_map>
#include "../parser/parser.h"
#include <cstdlib>
using namespace std;

enum class OpCode
{
    LOAD_CONST,
    LOAD_VAR,
    STORE_VAR,

    ADD,
    SUB,
    MUL,
    DIV,

    EQ,
    NE,
    LE,
    LT,
    GT,
    GE,
    
    AND,
    OR,

    JMP_FALSE,
    JMP,

    MOV,
    PRINT

};

class Bytecode
{
public:
    vector<uint32_t> code;

    unordered_map<string, int> regs;

    int nextRegister = 0;

    uint32_t encode(OpCode op, uint8_t dest, uint8_t src1, uint8_t src2);
    
    int generateExpr(Expr* e);

    void generateStatement(Statement* s);

    int emit(int i)
    {
        code.push_back(i);
        return code.size() - 1;
    }
};

