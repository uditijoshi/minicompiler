#pragma once

#include <map>
#include <string>
#include <vector>
#include "ast.h"

using namespace std;

class CodeGenerator
{
public:
    CodeGenerator() = default;
    ~CodeGenerator() = default;
    string Generate(const vector<FuncDecl> &functions);

private:
    string EscapeString(const string &s);
    string GenerateValue(const Value &val, string &labelOut);
    string GenerateExprValue(const BinaryExpr &val);

    map<string, int> mVariables;
    vector<string> mStringLiterals;
    int mStringCounter = 0;
};

