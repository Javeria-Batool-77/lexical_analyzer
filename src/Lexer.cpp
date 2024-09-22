#include "Lexer.h"

#include <cctype>
#include <unordered_set>

namespace {
const std::unordered_set<std::string> kKeywords = {
    "if", "else", "while", "do", "break", "continue", "int", "double",
    "float", "return", "char", "case", "long", "short", "typedef",
    "switch", "unsigned", "void", "static", "struct", "sizeof",
    "volatile", "enum", "const", "union", "extern", "bool"
};
}

std::string tokenTypeName(TokenType type) {
    switch (type) {
        case TokenType::Keyword:       return "KEYWORD";
        case TokenType::Identifier:    return "IDENTIFIER";
        case TokenType::Number:        return "NUMBER";
        case TokenType::StringLiteral: return "STRING LITERAL";
        case TokenType::CharLiteral:   return "CHAR LITERAL";
        case TokenType::Operator:      return "OPERATOR";
        case TokenType::Punctuator:    return "PUNCTUATOR";
        default:                       return "INVALID";
    }
}

Lexer::Lexer(std::string source) : source_(std::move(source)) {}

char Lexer::peek(size_t offset) const {
    size_t index = pos_ + offset;
    return index < source_.size() ? source_[index] : '\0';
}

char Lexer::advance() {
    char c = source_[pos_++];
    if (c == '\n') {
        line_++;
        column_ = 1;
    } else {
        column_++;
    }
    return c;
}

bool Lexer::isAtEnd() const {
    return pos_ >= source_.size();
}

void Lexer::skipWhitespace() {
    while (!isAtEnd()) {
        char c = peek();
        if (std::isspace(static_cast<unsigned char>(c))) {
            advance();
        } else if (c == '/' && peek(1) == '/') {
            while (!isAtEnd() && peek() != '\n') {
                advance();
            }
        } else if (c == '/' && peek(1) == '*') {
            advance();
            advance();
            while (!isAtEnd() && !(peek() == '*' && peek(1) == '/')) {
                advance();
            }
            if (!isAtEnd()) {
                advance();
                advance();
            }
        } else {
            break;
        }
    }
}

Token Lexer::readIdentifierOrKeyword() {
    std::string lexeme;
    while (!isAtEnd() && (std::isalnum(static_cast<unsigned char>(peek())) || peek() == '_')) {
        lexeme += advance();
    }
    TokenType type = kKeywords.count(lexeme) ? TokenType::Keyword : TokenType::Identifier;
    return Token{type, lexeme};
}

Token Lexer::readNumber() {
    std::string lexeme;
    bool sawDot = false;
    bool valid = true;
    while (!isAtEnd() && (std::isdigit(static_cast<unsigned char>(peek())) || peek() == '.')) {
        if (peek() == '.') {
            if (sawDot) {
                valid = false;
            }
            sawDot = true;
        }
        lexeme += advance();
    }
    return Token{valid ? TokenType::Number : TokenType::Invalid, lexeme};
}

Token Lexer::readStringLiteral() {
    std::string lexeme;
    lexeme += advance();  // opening quote
    bool closed = false;
    while (!isAtEnd()) {
        char c = advance();
        lexeme += c;
        if (c == '\\' && !isAtEnd()) {
            lexeme += advance();
            continue;
        }
        if (c == '"') {
            closed = true;
            break;
        }
        if (c == '\n') {
            break;
        }
    }
    return Token{closed ? TokenType::StringLiteral : TokenType::Invalid, lexeme};
}

Token Lexer::readCharLiteral() {
    std::string lexeme;
    lexeme += advance();  // opening quote
    bool closed = false;
    while (!isAtEnd()) {
        char c = advance();
        lexeme += c;
        if (c == '\\' && !isAtEnd()) {
            lexeme += advance();
            continue;
        }
        if (c == '\'') {
            closed = true;
            break;
        }
        if (c == '\n') {
            break;
        }
    }
    return Token{closed ? TokenType::CharLiteral : TokenType::Invalid, lexeme};
}

Token Lexer::readOperatorOrPunctuator() {
    char c = advance();
    std::string lexeme(1, c);

    auto matchSecond = [&](char expected) {
        if (!isAtEnd() && peek() == expected) {
            lexeme += advance();
            return true;
        }
        return false;
    };

    switch (c) {
        case '(': case ')': case '{': case '}':
        case '[': case ']': case ';': case ',':
            return Token{TokenType::Punctuator, lexeme};
        case '=': matchSecond('='); return Token{TokenType::Operator, lexeme};
        case '!': matchSecond('='); return Token{TokenType::Operator, lexeme};
        case '<': matchSecond('='); return Token{TokenType::Operator, lexeme};
        case '>': matchSecond('='); return Token{TokenType::Operator, lexeme};
        case '&': matchSecond('&'); return Token{TokenType::Operator, lexeme};
        case '|': matchSecond('|'); return Token{TokenType::Operator, lexeme};
        case '+':
            if (!matchSecond('+')) {
                matchSecond('=');
            }
            return Token{TokenType::Operator, lexeme};
        case '-':
            if (!matchSecond('-') && !matchSecond('=')) {
                matchSecond('>');
            }
            return Token{TokenType::Operator, lexeme};
        case '*': matchSecond('='); return Token{TokenType::Operator, lexeme};
        case '/': matchSecond('='); return Token{TokenType::Operator, lexeme};
        case '%': case '^': case '~':
            return Token{TokenType::Operator, lexeme};
        default:
            return Token{TokenType::Invalid, lexeme};
    }
}

std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;
    while (true) {
        skipWhitespace();
        if (isAtEnd()) {
            break;
        }
        int startLine = line_;
        int startColumn = column_;
        char c = peek();
        Token tok;
        if (std::isalpha(static_cast<unsigned char>(c)) || c == '_') {
            tok = readIdentifierOrKeyword();
        } else if (std::isdigit(static_cast<unsigned char>(c))) {
            tok = readNumber();
        } else if (c == '"') {
            tok = readStringLiteral();
        } else if (c == '\'') {
            tok = readCharLiteral();
        } else {
            tok = readOperatorOrPunctuator();
        }
        tok.line = startLine;
        tok.column = startColumn;
        tokens.push_back(tok);
    }
    return tokens;
}
