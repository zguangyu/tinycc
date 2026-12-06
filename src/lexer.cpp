#include "lexer.h"

token_t Lexer::next()
{
    token_t t;
    char c;
    skipWhitespace();

    t.type = TOKEN_INVALID;
    t.line_num = line_num;
    t.col_num = col_num;
    
    if (isEof()) {
        t.type = TOKEN_EOF;
        return t;
    }
    c = peekChar();
    if (c == '+') { // TODO: handle +=, ++
        t.type = TOKEN_PLUS;
        getChar();
    }
    else if (c == '-') { // TODO: handle -=, --
        t.type = TOKEN_MINUS;
        getChar();
    }
    else if (c == '*') { // TODO: handle *=
        t.type = TOKEN_STAR;
        t.val = c;
        getChar();
    }
    else if (c == '/') { // TODO: handle /=
        t.type = TOKEN_SLASH;
        getChar();
    }
    else if (std::isdigit(c)) { // TODO: handle decimals
        char *next_pos;
        t.type = TOKEN_NUMBER;
        t.val = std::strtod(input+pos, &next_pos);
        pos = next_pos - input;
    }
    else if (c == '(') {
        t.type = TOKEN_LPAREN;
        getChar();
    }
    else if (c == ')') {
        t.type = TOKEN_RPAREN;
        getChar();
    }
    else if (c == '{') {
        t.type = TOKEN_LBRACE;
        getChar();
    }
    else if (c == '}') {
        t.type = TOKEN_RBRACE;
        getChar();
    }
    else if (c == ';') {
        t.type = TOKEN_SEMI;
        getChar();
    }
    else if (c == ':') {
        t.type = TOKEN_COLON;
        getChar();
    }
    else if (c == ',') {
        t.type = TOKEN_COMMA;
        getChar();
    }
    else if (c == '=') {
        getChar();
        if (peekChar() == '=') {
            t.type = TOKEN_EQ;
            getChar();
        }
        else {
            t.type = TOKEN_ASSIGN;
        }
    }
    else if (c == '!') {
        getChar();
        if (peekChar() == '=') {
            t.type = TOKEN_NE;
            getChar();
        }
        else {
            t.type = TOKEN_NOT;
        }
    }
    else if (c == '<') {
        getChar();
        if (peekChar() == '=') {
            t.type = TOKEN_LE;
            getChar();
        }
        else {
            t.type = TOKEN_LT;
        }
    }
    else if (c == '>') {
        getChar();
        if (peekChar() == '=') {
            t.type = TOKEN_GE;
            getChar();
        }
        else {
            t.type = TOKEN_GT;
        }
    }
    else if (std::isalpha(c) || c == '_') {
        std::string buf;
        while (std::isalpha(peekChar()) || std::isdigit(peekChar()) || peekChar() == '_') {
            buf += getChar();
        }
        if (buf == "int") {
            t.type = TOKEN_KW_INT;
        }
        else if (buf == "double") {
            t.type = TOKEN_KW_DOUBLE;
        }
        else if (buf == "float") {
            t.type = TOKEN_KW_FLOAT;
        }
        else if (buf == "void") {
            t.type = TOKEN_KW_VOID;
        }
        else if (buf == "return") {
            t.type = TOKEN_KW_RETURN;
        }
        else if (buf == "if") {
            t.type = TOKEN_KW_IF;
        }
        else if (buf == "else") {
            t.type = TOKEN_KW_ELSE;
        }
        else if (buf == "while") {
            t.type = TOKEN_KW_WHILE;
        }
        else if (buf == "for") {
            t.type = TOKEN_KW_FOR;
        }
        else if (buf == "break") {
            t.type = TOKEN_KW_BREAK;
        }
        else if (buf == "continue") {
            t.type = TOKEN_KW_CONTINUE;
        }
        else {
            t.type = TOKEN_IDENT;
            t.val = buf;
        }
    }
    return t;
}
