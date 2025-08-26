#pragma once

#include <string>

using namespace std;

enum TokenType
{
    IDENTIFIER,
    NUMBER,
    FLOAT,
    STRING,
    PLUS,
    MINUS,
    STAR,
    SLASH,
    LPAREN,
    RPAREN,
    LBRACE,
    RBRACE,
    SEMICOLON,
    COMMA,
    EQUAL,
    PRINT,
    RETURN,
    INT,
    MAIN,
    END
};

struct Token
{
    TokenType type;
    string value;
    int line;

    Token(TokenType type, string value, int line)
        : type(type), value(value), line(line) {}
};
