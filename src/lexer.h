#ifndef LEXER_H
#define LEXER_H

#include <variant>
#include <iostream>


enum TokenKind {
    TOKEN_NONE,
    TOKEN_KW_INT,
    TOKEN_KW_FLOAT,
    TOKEN_KW_DOUBLE,
    TOKEN_KW_RETURN,
    TOKEN_KW_IF,
    TOKEN_KW_ELSE,
    TOKEN_KW_WHILE,
    TOKEN_KW_FOR,
    TOKEN_KW_BREAK,
    TOKEN_KW_CONTINUE,
    TOKEN_KW_VOID,
    TOKEN_IDENT,
    TOKEN_NUMBER,
    TOKEN_EQ,
    TOKEN_NE,
    TOKEN_LT,
    TOKEN_GT,
    TOKEN_LE,
    TOKEN_GE,
    TOKEN_ASSIGN,
    TOKEN_PLUS,
    TOKEN_MINUS,
    TOKEN_STAR,
    TOKEN_SLASH,
    TOKEN_NOT,
    TOKEN_LPAREN,
    TOKEN_RPAREN,
    TOKEN_LBRACE,
    TOKEN_RBRACE,
    TOKEN_SEMI,
    TOKEN_COLON,
    TOKEN_COMMA,
    TOKEN_INVALID,
    TOKEN_EOF
};

struct token_t {
    TokenKind type;
    std::variant<double, float, int, std::string> val;
    size_t line_num;
    size_t col_num;
};

class Lexer {
public:
    Lexer(const char* str) :
        input(str), pos(0), line_num(1), col_num(0) {}

    char getChar() {
        if (input[pos] == '\n') {
            line_num++;
            col_num = 0;
        } else {
            col_num++;
        }
        return input[pos++];
    }

    char peekChar() {
        return input[pos];
    }

    bool isEof() {
        return input[pos] == '\0';
    }

    void skipWhitespace() {
        while (std::isspace(input[pos])) {
            getChar();
        }
    }

    token_t next();

private:
    const char* input;
    size_t pos;
    size_t line_num;
    size_t col_num;
};


#endif
