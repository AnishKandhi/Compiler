#pragma once

#include <unordered_map>
#include <string>
#include "../parser/ast.h"

using namespace std;


class SemanticAnalyzer
{
private:
    unordered_map<string, string> symbols;
public:
    void analyze(Statement* s);
    string analyzeExpr(Expr* e);
};