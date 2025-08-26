#pragma once

#include <string>
#include <vector>
#include <variant>

using namespace std;

struct Expr;
struct Stmt;

struct NumberLiteral
{
    double value;
};

struct StringLiteral
{
    string value;
};

struct Identifier
{
    string name;
};

using Value = variant<NumberLiteral, StringLiteral, Identifier>;

struct BinaryExpr
{
    Value left;
    string op;
    Value right;
};

struct CallExpr
{
    Identifier callee;
    vector<Value> args;
};

struct Expr
{
    variant<Value, BinaryExpr, CallExpr> expr;
};

struct VarDecl
{
    Identifier name;
    variant<Value, BinaryExpr> value;
};

struct PrintStmt
{
    vector<Value> args; // first = format string, rest = values
};

struct ReturnStmt
{
    Value value;
};

struct FuncDecl
{
    Identifier name;
    vector<Identifier> params;
    vector<Stmt> body;
};

struct Stmt
{
    variant<VarDecl, PrintStmt, ReturnStmt, Expr> stmt;
};
