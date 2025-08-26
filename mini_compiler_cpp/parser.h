#pragma once

#include "tokens.h"
#include "ast.h"
#include <vector>

class Parser
{
public:
    Parser() = default;
    ~Parser() = default;
    Parser(vector<Token> tokens);
    vector<FuncDecl> Parse();

private:
    Token Peek();
    Token Advance();
    bool Match(TokenType type);
    Expr ParsePrimary();
    Expr ParseExpr();

    vector<Token> mTokens;
    size_t mCurrent = 0;
};
