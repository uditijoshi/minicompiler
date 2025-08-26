#include "tokenizer.h"
#include <stdexcept>

vector<Token> Tokenizer::Tokenize(const string &source)
{
    vector<Token> tokens;
    int line = 1;
    size_t i = 0;

    while (i < source.size())
    {
        char c = source[i];
        if (isspace(c))
        {
            if (c == '\n')
                line++;
            i++;
        }
        else if (isdigit(c))
        {
            string num;
            bool isFloat = false;
            while (i < source.size() && (isdigit(source[i]) || source[i] == '.'))
            {
                if (source[i] == '.')
                    isFloat = true;
                num += source[i++];
            }
            tokens.emplace_back(isFloat ? TokenType::FLOAT : TokenType::NUMBER, num, line);
        }
        else if (c == '"')
        {
            i++;
            string str;
            while (i < source.size() && source[i] != '"')
            {
                str += source[i++];
            }
            if (i >= source.size())
                throw runtime_error("Unterminated string literal");
            i++;
            tokens.emplace_back(TokenType::STRING, str, line);
        }
        else if (isalpha(c))
        {
            string ident;
            while (i < source.size() && isalnum(source[i]))
            {
                ident += source[i++];
            }
            if (ident == "printf")
                tokens.emplace_back(TokenType::PRINT, ident, line);
            else if (ident == "return")
                tokens.emplace_back(TokenType::RETURN, ident, line);
            else if (ident == "int")
                tokens.emplace_back(TokenType::INT, ident, line);
            else if (ident == "main")
                tokens.emplace_back(TokenType::MAIN, ident, line);
            else
                tokens.emplace_back(TokenType::IDENTIFIER, ident, line);
        }
        else
        {
            switch (c)
            {
            case '+':
                tokens.emplace_back(TokenType::PLUS, "+", line);
                break;
            case '-':
                tokens.emplace_back(TokenType::MINUS, "-", line);
                break;
            case '*':
                tokens.emplace_back(TokenType::STAR, "*", line);
                break;
            case '/':
                tokens.emplace_back(TokenType::SLASH, "/", line);
                break;
            case '(':
                tokens.emplace_back(TokenType::LPAREN, "(", line);
                break;
            case ')':
                tokens.emplace_back(TokenType::RPAREN, ")", line);
                break;
            case '{':
                tokens.emplace_back(TokenType::LBRACE, "{", line);
                break;
            case '}':
                tokens.emplace_back(TokenType::RBRACE, "}", line);
                break;
            case ';':
                tokens.emplace_back(TokenType::SEMICOLON, ";", line);
                break;
            case ',':
                tokens.emplace_back(TokenType::COMMA, ",", line);
                break;
            case '=':
                tokens.emplace_back(TokenType::EQUAL, "=", line);
                break;
            default:
                throw runtime_error("Unexpected character: " + string(1, c));
            }
            i++;
        }
    }
    tokens.emplace_back(TokenType::END, "", line);
    return tokens;
}
