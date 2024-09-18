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
};

std::string tokenTypeName(TokenType type);

class Lexer {
public:
    explicit Lexer(std::string source);

    std::vector<Token> tokenize();

private:
    std::string source_;
    size_t pos_ = 0;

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
