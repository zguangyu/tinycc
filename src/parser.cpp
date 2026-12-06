#include "parser.h"

std::unique_ptr<AstNode> Parser::parse()
{
    auto node = std::make_unique<AstNode>();
    node->type = AST_PROG;
    auto child = parse_func();
    while (child != nullptr) {
        node->children.push_back(std::move(child));
        child = parse_func();
    }
    return node;
}

std::unique_ptr<AstNode> Parser::parse_func()
{
    if (peek().type == TOKEN_EOF)
        return nullptr;
    auto node = std::make_unique<AstNode>();
    node->type = AST_FUNC;
    node->children.push_back(parse_type());
    node->children.push_back(parse_ident());
    if (peek().type != TOKEN_LPAREN)
        error();
    next();
    if (peek().type != TOKEN_RPAREN) {
        node->children.push_back(parse_param());        
    }
    if (peek().type != TOKEN_RPAREN) {
        error();
    }
    next();
    node->children.push_back(parse_block());
    return node;
}

std::unique_ptr<AstNode> Parser::parse_param()
{
    auto node = std::make_unique<AstNode>();
    node->type = AST_PARAM;
    node->children.push_back(parse_type());
    node->children.push_back(parse_ident());
    while (peek().type == TOKEN_COMMA) {
        next();
        node->children.push_back(parse_type());
        node->children.push_back(parse_ident());
    }
    return node;
}

std::unique_ptr<AstNode> Parser::parse_type()
{
    if (peek().type == TOKEN_KW_INT ||
        peek().type == TOKEN_KW_FLOAT ||
        peek().type == TOKEN_KW_DOUBLE ||
        peek().type == TOKEN_KW_VOID)
    {
        auto node = std::make_unique<AstNode>();
        node->type = AST_TYPE;
        node->token = peek();
        next();
        return node;
    }
    else
        error();
    return nullptr;
}

std::unique_ptr<AstNode> Parser::parse_ident()
{
    if (peek().type != TOKEN_IDENT) {
        error();
        return nullptr;
    }

    auto node = std::make_unique<AstNode>();
    node->type = AST_IDENT;
    node->token = peek();
    next();
    return node;
}

std::unique_ptr<AstNode> Parser::parse_block()
{
    auto node = std::make_unique<AstNode>();
    node->type = AST_BLOCK;
    if (peek().type != TOKEN_LBRACE)
        error();
    next();
    while (peek().type != TOKEN_RBRACE && peek().type != TOKEN_EOF) {
        auto child = parse_stmt();
        if (child != nullptr)
            node->children.push_back(std::move(child));
    }
    if (peek().type != TOKEN_RBRACE)
        error();
    next();
    return node;
}

std::unique_ptr<AstNode> Parser::parse_stmt()
{
    if (peek().type == TOKEN_KW_IF)
        return parse_if();
    else if (peek().type == TOKEN_KW_FOR)
        return parse_for();
    else if (peek().type == TOKEN_KW_WHILE)
        return parse_while();
    else if (peek().type == TOKEN_KW_RETURN)
        return parse_return();
    else if (peek().type == TOKEN_KW_INT || peek().type == TOKEN_KW_FLOAT || peek().type == TOKEN_KW_DOUBLE)
        return parse_var_decl();
    else if (peek().type == TOKEN_IDENT) {
        next();
        if (peek().type == TOKEN_ASSIGN) {
            reverse();
            return parse_assign();
        }
        else {
            reverse();
            auto node = parse_expr();
            if (peek().type != TOKEN_SEMI)
                error();
            next();
            return node;
        }
    }
    else if (peek().type == TOKEN_LBRACE)
        return parse_block();
    else
        error();
    return nullptr;
}

std::unique_ptr<AstNode> Parser::parse_var_decl()
{
    auto node = std::make_unique<AstNode>();
    node->type = AST_VAR_DECL;
    node->children.push_back(parse_type());
    node->children.push_back(parse_ident());
    if (peek().type == TOKEN_ASSIGN) {
        next();
        node->children.push_back(parse_expr());
    }
    if (peek().type != TOKEN_SEMI)
        error();
    next();
    return node;
}

std::unique_ptr<AstNode> Parser::parse_assign()
{
    auto node = std::make_unique<AstNode>();
    node->type = AST_ASSIGN;
    node->children.push_back(parse_ident());
    next();
    node->children.push_back(parse_expr());
    if (peek().type != TOKEN_SEMI)
        error();
    next();
    return node;
}

std::unique_ptr<AstNode> Parser::parse_arg()
{
    auto node = std::make_unique<AstNode>();
    node->type = AST_ARG;
    node->children.push_back(parse_expr());
    while (peek().type == TOKEN_COMMA) {
        next();
        node->children.push_back(parse_expr());
    }
    return node;
}

std::unique_ptr<AstNode> Parser::parse_func_call()
{
    std::cout << "parse func_call" << std::endl;
    auto node = std::make_unique<AstNode>();
    node->type = AST_FUNC_CALL;
    node->children.push_back(parse_ident());
    if (peek().type != TOKEN_LPAREN)
        error();
    next();
    if (peek().type != TOKEN_RPAREN) {
        node->children.push_back(parse_arg());        
    }
    if (peek().type != TOKEN_RPAREN)
        error();
    next();
    return node;
}

std::unique_ptr<AstNode> Parser::parse_expr()
{
    std::cout << "parse expr" << std::endl;
    auto node = parse_rel_expr();
    while (peek().type == TOKEN_EQ || peek().type == TOKEN_NE) {
        auto node_op = std::make_unique<AstNode>();
        node_op->type = AST_EQ_EXPR;
        node_op->token = peek();
        next();
        node_op->children.push_back(std::move(node));
        node_op->children.push_back(parse_rel_expr());
        node = std::move(node_op);
    }
    return node;
}

std::unique_ptr<AstNode> Parser::parse_rel_expr()
{
    auto node = parse_add_expr();
    while (peek().type == TOKEN_LT || peek().type == TOKEN_GT ||
           peek().type == TOKEN_LE || peek().type == TOKEN_GE) {
        auto node_op = std::make_unique<AstNode>();
        node_op->type = AST_REL_EXPR;
        node_op->token = peek();
        next();
        node_op->children.push_back(std::move(node));
        node_op->children.push_back(parse_add_expr());
        node = std::move(node_op);
    }
    return node;
}

std::unique_ptr<AstNode> Parser::parse_add_expr()
{
    auto node = parse_mul_expr();
    while (peek().type == TOKEN_PLUS || peek().type == TOKEN_MINUS) {
        auto node_op = std::make_unique<AstNode>();
        node_op->type = AST_ADD_EXPR;
        node_op->token = peek();
        next();
        node_op->children.push_back(std::move(node));
        node_op->children.push_back(parse_mul_expr());
        node = std::move(node_op);
    }
    return node;
}

std::unique_ptr<AstNode> Parser::parse_mul_expr()
{
    auto node = parse_unary_expr();
    while (peek().type == TOKEN_STAR || peek().type == TOKEN_SLASH) {
        auto node_op = std::make_unique<AstNode>();
        node_op->type = AST_MUL_EXPR;
        node_op->token = peek();
        next();
        node_op->children.push_back(std::move(node));
        node_op->children.push_back(parse_unary_expr());
        node = std::move(node_op);
    }
    return node;
}

std::unique_ptr<AstNode> Parser::parse_unary_expr()
{
    if (peek().type == TOKEN_MINUS || peek().type == TOKEN_NOT) {
        auto node_op = std::make_unique<AstNode>();
        node_op->type = AST_UNARY_EXPR;
        node_op->token = peek();
        next();
        node_op->children.push_back(parse_primary());
        return node_op;
    }
    return parse_primary();
}

std::unique_ptr<AstNode> Parser::parse_primary()
{
    if (peek().type == TOKEN_NUMBER) {
        auto node = std::make_unique<AstNode>();
        node->type = AST_NUM;
        node->token = peek();
        next();
        return node;
    }
    else if (peek().type == TOKEN_IDENT) {
        next();
        if (peek().type == TOKEN_LPAREN) {
            reverse();
            return parse_func_call();
        }
        reverse();
        auto node = std::make_unique<AstNode>();
        node->type = AST_IDENT;
        node->token = peek();
        next();
        return node;
    }
    else if (peek().type == TOKEN_LBRACE) {
        next();
        auto node = parse_expr();
        if (peek().type != TOKEN_RBRACE)
            error();
        next();
        return node;
    }
    else
        error();
    return nullptr;
}

std::unique_ptr<AstNode> Parser::parse_if()
{
    auto node = std::make_unique<AstNode>();
    node->type = AST_IF;
    if (peek().type != TOKEN_KW_IF)
        error();
    next();
    if (peek().type != TOKEN_LPAREN)
        error();
    next();
    node->children.push_back(parse_expr());
    if (peek().type != TOKEN_RPAREN)
        error();
    next();
    node->children.push_back(parse_block());
    if (peek().type == TOKEN_KW_ELSE) {
        next();
        node->children.push_back(parse_block());
    }
    return node;
}

std::unique_ptr<AstNode> Parser::parse_for()
{
    auto node = std::make_unique<AstNode>();
    node->type = AST_FOR;
    if (peek().type != TOKEN_KW_FOR)
        error();
    next();
    if (peek().type != TOKEN_LPAREN)
        error();
    next();
    node->children.push_back(parse_stmt());
    if (peek().type != TOKEN_SEMI)
        error();
    next();
    node->children.push_back(parse_expr());
    if (peek().type != TOKEN_SEMI)
        error();
    next();
    node->children.push_back(parse_stmt());
    if (peek().type != TOKEN_RPAREN)
        error();
    next();
    node->children.push_back(parse_block());
    return node;
}

std::unique_ptr<AstNode> Parser::parse_while()
{
    auto node = std::make_unique<AstNode>();
    node->type = AST_WHILE;
    if (peek().type != TOKEN_KW_WHILE)
        error();
    next();
    if (peek().type != TOKEN_LPAREN)
        error();
    next();
    node->children.push_back(parse_expr());
    if (peek().type != TOKEN_RPAREN)
        error();
    next();
    node->children.push_back(parse_block());
    return node;
}

std::unique_ptr<AstNode> Parser::parse_return()
{
    auto node = std::make_unique<AstNode>();
    node->type = AST_RETURN;
    if (peek().type != TOKEN_KW_RETURN)
        error();
    next();
    node->children.push_back(parse_expr());
    if (peek().type != TOKEN_SEMI)
        error();
    next();
    return node;
}

void Parser::error()
{
    std::cout << "error at" << peek().line_num << ":" << peek().col_num << " > " << peek().type << std::endl;
    throw "parse error";
}

/*
std::unique_ptr<AstNode> parse_e() {
    AstNode* node = parse_t();
    while (peek().type == TOKEN_ADD) {
        AstNode *op = new AstNode {AST_ADD, peek(), node, nullptr};
        next();
        op->right = parse_t();
        node = op;
    }
    return node;
}

std::unique_ptr<AstNode> parse_t() {
    AstNode* node = parse_f();
    while (peek().type == TOKEN_MUL) {
        AstNode *op = new AstNode {AST_MUL, peek(), node, nullptr};
        next();
        op->right = parse_f();
        node = op;
    }
    return node;
}

std::unique_ptr<AstNode> parse_f() {
    if (peek().type == TOKEN_NUMBER) {
        AstNode* node = new AstNode {AST_NUM, peek(), nullptr, nullptr};
        next();
        return node;
    }
    else if (peek().type == TOKEN_LBRACE) {
        next();
        AstNode *node = parse_e();
        if (peek().type != TOKEN_RBRACE) {
            std::cout << peek().type << std::endl;
            throw "brace missmatch";
        }
        next();
        return node;
    }
    else {
        std::cout << peek().type << std::endl;
        throw "parse error";
    }
}
*/