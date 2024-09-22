#pragma once

#include <string>
#include <vector>

enum class TokenType {
    Keyword,
    Identifier,
    Number,
    StringLiteral,
    CharLiteral,
    Operator,
    Punctuator,
    Invalid
};

struct Token {
    TokenType type;
    std::string lexeme;
    int line = 1;
    int column = 1;
};

std::string tokenTypeName(TokenType type);

class Lexer {
public:
    explicit Lexer(std::string source);

    std::vector<Token> tokenize();

private:
    std::string source_;
    size_t pos_ = 0;
    int line_ = 1;
    int column_ = 1;

    char peek(size_t offset = 0) const;
    char advance();
    bool isAtEnd() const;

    void skipWhitespace();

    Token readIdentifierOrKeyword();
    Token readNumber();
    Token readStringLiteral();
    Token readCharLiteral();
    Token readOperatorOrPunctuator();
};
