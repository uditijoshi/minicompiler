#pragma once

#include "tokens.h"
#include <vector>
#include<string>

class Tokenizer {
    public:
    Tokenizer() = default;
    ~Tokenizer() = default;
    vector<Token> Tokenize(const string& source);
};
