#include <iostream>
#include <fstream>
#include <variant>
#include <vector>
#include "lexer.h"
#include "parser.h"


/*
void free_ast(AstNode *root)
{
    if (root->left != nullptr) {
        free_ast(root->left);
    }
    if (root->right != nullptr) {
        free_ast(root->right);
    }
    delete root;
}

double eval_ast(AstNode *root)
{
    if (root->type == AST_NUM) {
        return std::get<double>(root->token.val);
    }
    else if (root->type == AST_ADD) {
        double left = eval_ast(root->left);
        double right = eval_ast(root->right);
        char op = std::get<char>(root->token.val);
        if (op == '+') {
            return left + right;
        }
        else {
            return left - right;
        }
    }
    else if (root->type == AST_MUL) {
        double left = eval_ast(root->left);
        double right = eval_ast(root->right);
        char op = std::get<char>(root->token.val);
        if (op == '*') {
            return left * right;
        }
        else {
            return left / right;
        }
    }
}
*/

std::string ast_name[] = {
    "AST_PROG",
    "AST_FUNC",
    "AST_PARAM",
    "AST_TYPE",
    "AST_BLOCK",
    "AST_STMT",
    "AST_VAR_DECL",
    "AST_ASSIGN",
    "AST_FUNC_CALL",
    "AST_ARG",
    "AST_RETURN",
    "AST_IF",
    "AST_WHILE",
    "AST_FOR",
    "AST_BREAK",
    "AST_CONTINUE",
    "AST_EQ_EXPR",
    "AST_REL_EXPR",
    "AST_ADD_EXPR",
    "AST_MUL_EXPR",
    "AST_UNARY_EXPR",
    "AST_PRIMARY",
    "AST_IDENT",
    "AST_NUM"
};

std::string ast_to_string(AstNode *root)
{
    return ast_name[root->type];
}

void print_ast(AstNode *root, int depth = 0)
{
    if (root == nullptr) return;
    std::cout << std::string(depth * 2, ' ') << ast_to_string(root) << std::endl;
    for (auto &child : root->children) {
        print_ast(child.get(), depth + 1);
    }
}

std::string read_file(const std::string& path)
{
    std::ifstream fs(path, std::ios::in | std::ios::binary);
    if (!fs.is_open())
    {
        throw std::runtime_error("cannot open file: " + path);
    }

    // 拿到文件大小
    fs.seekg(0, std::ios::end);
    auto size = fs.tellg();
    fs.seekg(0, std::ios::beg);

    std::string buf;
    buf.resize(static_cast<size_t>(size));
    fs.read(buf.data(), buf.size());

    if (!fs)
    {
        throw std::runtime_error("read file failed: " + path);
    }
    return buf;
}

int main(int argc, char *argv[])
{
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <file>" << std::endl;
        return 1;
    }

    std::string str = read_file(argv[1]);
    Lexer lexer(str.c_str());
    std::cout << "start parsing" << std::endl;

    Parser parser(&lexer);

    auto root = parser.parse();

    print_ast(root.get());

    return 0;
}