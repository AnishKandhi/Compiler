#include "./lexer/lexer.h"
#include "./parser/parser.h"
#include "./interpreter/interpreter.h"
#include "./semantic/semantic.h"
#include <cctype>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include "./bytecode/bytecode.h"
#include "./vm/vm.h"
#include <bitset>
#include <fstream>
using namespace std;



int main()
{

    ifstream code("code.txt");
    string inp;
    string line;
    while (getline(code, line))
    {
        inp += line;
    }
    vector<Token> tokens = tokenize(inp);
   


    Parser parser(tokens);
    vector<Statement*> statements;
    SemanticAnalyzer analyzer;
    while (parser.peek().type != TokenType::END) {
        statements.push_back(parser.parseLine());
    }

    for (Statement* statement : statements) {
        analyzer.analyze(statement);
    }
    
    // for (Statement* statement : statements) {
    //     Interpreter::interpret(statement);
    // }

    Bytecode bc;
    for (Statement* statement : statements)
    {
        bc.generateStatement(statement);
    }

    VM vm;
    vm.execute(bc.code);
  
    
    // for (uint32_t inst : bc.code)
    // {
    //     OpCode op = static_cast<OpCode>((inst >> 24) & 0xFF);
    //     int a = (inst >> 16) & 0xFF;
    //     int b = (inst >> 8) & 0xFF;
    //     int c = inst & 0xFF;

    //     cout << static_cast<int>(op)
    //         << " "
    //         << a << " "
    //         << b << " "
    //         << c << endl;
    // }

    return 0;
}

//g++ -I. main.cpp lexer\lexer.cpp parser\parser.cpp interpreter\interpreter.cpp semantic\semantic.cpp bytecode/bytecode.cpp vm/vm.cpp -o c