#ifndef PARSER_H
#define PARSER_H

#include <memory>
#include <vector>
#include "lexer.h"

enum AstKind {
    AST_PROG,
    AST_FUNC,
    AST_PARAM,
    AST_TYPE,
    AST_BLOCK,
    AST_STMT,
    AST_VAR_DECL,
    AST_ASSIGN,
    AST_FUNC_CALL,
    AST_ARG,
    AST_RETURN,
    AST_IF,
    AST_WHILE,
    AST_FOR,
    AST_BREAK,
    AST_CONTINUE,
    AST_EQ_EXPR,
    AST_REL_EXPR,
    AST_ADD_EXPR,
    AST_MUL_EXPR,
    AST_UNARY_EXPR,
    AST_PRIMARY,
    AST_IDENT,
    AST_NUM
};

struct AstNode {
    AstKind type;
    token_t token;
    std::vector<std::unique_ptr<AstNode> > children;
};


class Parser
{
public:
    Parser(Lexer *lexer) : m_lexer(lexer) {
        token_back = token_tmp = m_lexer->next();
    }

    token_t peek() {
        if (reversed) {
            return token_back;
        }
        return token_tmp;
    }

    void next() {
        if (reversed) {
            reversed = false;
            return;
        }
        token_back = token_tmp;
        token_tmp = m_lexer->next();
    }

    void reverse() {
        reversed = true;
    }

    std::unique_ptr<AstNode> parse();

    std::unique_ptr<AstNode> parse_func();
    std::unique_ptr<AstNode> parse_param();
    std::unique_ptr<AstNode> parse_type();
    std::unique_ptr<AstNode> parse_block();
    std::unique_ptr<AstNode> parse_stmt();
    std::unique_ptr<AstNode> parse_var_decl();
    std::unique_ptr<AstNode> parse_assign();
    std::unique_ptr<AstNode> parse_func_call();
    std::unique_ptr<AstNode> parse_arg();
    std::unique_ptr<AstNode> parse_return();
    std::unique_ptr<AstNode> parse_if();
    std::unique_ptr<AstNode> parse_while();
    std::unique_ptr<AstNode> parse_for();
    std::unique_ptr<AstNode> parse_break();
    std::unique_ptr<AstNode> parse_continue();
    std::unique_ptr<AstNode> parse_expr();
    std::unique_ptr<AstNode> parse_rel_expr();
    std::unique_ptr<AstNode> parse_add_expr();
    std::unique_ptr<AstNode> parse_mul_expr();
    std::unique_ptr<AstNode> parse_unary_expr();
    std::unique_ptr<AstNode> parse_primary();
    std::unique_ptr<AstNode> parse_ident();
    std::unique_ptr<AstNode> parse_num();

    void error();

private:
    Lexer *m_lexer;
    token_t token_tmp;
    token_t token_back;
    bool reversed = false;
};

#endif

