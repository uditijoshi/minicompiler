#include <iostream>
#include "parser.h"

Parser::Parser(vector<Token> tokens) : mTokens(tokens) {}

Token Parser::Peek() { return mTokens[mCurrent]; }
Token Parser::Advance() { return mTokens[mCurrent++]; }

bool Parser::Match(TokenType type)
{
    if (Peek().type == type)
    {
        Advance();
        return true;
    }
    return false;
}

Expr Parser::ParsePrimary()
{
    Token token = Advance();
    Expr expr;

    switch (token.type)
    {
    case TokenType::NUMBER:
    case TokenType::FLOAT:
        expr.expr = Value{NumberLiteral{stod(token.value)}};
        break;
    case TokenType::STRING:
        expr.expr = Value{StringLiteral{token.value}};
        break;
    case TokenType::IDENTIFIER:
        if (Peek().type == TokenType::LPAREN)
        {
            CallExpr call;
            call.callee = Identifier{token.value};
            Advance();
            while (Peek().type != TokenType::RPAREN)
            {
                Expr arg = ParseExpr();
                if (holds_alternative<Value>(arg.expr))
                {
                    call.args.push_back(get<Value>(arg.expr));
                }
                if (Peek().type != TokenType::RPAREN)
                {
                    Match(TokenType::COMMA);
                }
            }
            Match(TokenType::RPAREN);
            expr.expr = call;
        }
        else
        {
            expr.expr = Value{Identifier{token.value}};
        }
        break;
    case TokenType::LPAREN:
    {
        Expr inner = ParseExpr();
        Match(TokenType::RPAREN);
        return inner;
    }
    default:
        throw runtime_error("Unexpected token");
    }
    return expr;
}

Expr Parser::ParseExpr()
{
    Expr left = ParsePrimary();

    while (Peek().type == TokenType::PLUS ||
           Peek().type == TokenType::MINUS ||
           Peek().type == TokenType::STAR ||
           Peek().type == TokenType::SLASH)
    {
        Token op = Advance();
        Expr right = ParsePrimary();

        BinaryExpr binExpr;
        if (holds_alternative<Value>(left.expr))
        {
            binExpr.left = get<Value>(left.expr);
        }
        if (holds_alternative<Value>(right.expr))
        {
            binExpr.right = get<Value>(right.expr);
        }
        binExpr.op = op.value;

        left.expr = binExpr;
    }
    return left;
}

vector<FuncDecl> Parser::Parse()
{
    vector<FuncDecl> functions;

    while (Peek().type != TokenType::END)
    {
        if (Match(TokenType::INT))
        {
            if (Peek().type == TokenType::MAIN)
            {
                Token name = Advance();
                FuncDecl func;
                func.name = Identifier{name.value};

                Match(TokenType::LPAREN);
                Match(TokenType::RPAREN);
                Match(TokenType::LBRACE);

                while (Peek().type != TokenType::RBRACE)
                {
                    Stmt stmt;
                    if (Peek().type == TokenType::INT)
                    {
                        Advance();
                        Token ident = Advance();
                        Match(TokenType::EQUAL);
                        Expr expr = ParseExpr();
                        Match(TokenType::SEMICOLON);

                        VarDecl var;
                        var.name = Identifier{ident.value};
                        if (holds_alternative<Value>(expr.expr))
                        {
                            var.value = get<Value>(expr.expr);
                        }
                        else if (holds_alternative<BinaryExpr>(expr.expr))
                        {
                            var.value = get<BinaryExpr>(expr.expr);
                        }
                        stmt.stmt = var;
                    }
                    else if (Peek().type == TokenType::PRINT)
                    {
                        Advance(); // printf
                        Match(TokenType::LPAREN);
                        PrintStmt print;
                        while (Peek().type != TokenType::RPAREN)
                        {
                            Expr expr = ParseExpr();
                            if (holds_alternative<Value>(expr.expr))
                            {
                                print.args.push_back(get<Value>(expr.expr));
                            }
                            if (Peek().type != TokenType::RPAREN)
                                Match(TokenType::COMMA);
                        }
                        Match(TokenType::RPAREN);
                        Match(TokenType::SEMICOLON);
                        stmt.stmt = print;
                    }
                    else if (Peek().type == TokenType::RETURN)
                    {
                        Advance();
                        ReturnStmt ret;
                        Expr expr = ParseExpr();
                        if (holds_alternative<Value>(expr.expr))
                        {
                            ret.value = get<Value>(expr.expr);
                        }
                        stmt.stmt = ret;
                        Match(TokenType::SEMICOLON);
                    }
                    else
                    {
                        Advance();
                    }
                    func.body.push_back(stmt);
                }
                Match(TokenType::RBRACE);
                functions.push_back(func);
            }
        }
    }
    return functions;
}
