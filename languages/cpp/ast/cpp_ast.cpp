
#include <iostream>
#include <cstring>
#include <cstdlib>
#include "cpp_ast.h"

static CPPASTNode *create_ast_node(CPPNode *source) {
    if (!source) return nullptr;

    CPPASTNode *node = (CPPASTNode *)calloc(1, sizeof(CPPASTNode));

    if (!node) {
        std::cerr << "AST memory allocation failed\n";
        exit(EXIT_FAILURE);
    }

    node->type = source->type;
    snprintf(node->value, sizeof(node->value), "%s", source->value);

    node->left = create_ast_node(source->left);
    node->right = create_ast_node(source->right);
    node->next = create_ast_node(source->next);

    return node;
}

CPPASTNode *cpp_ast_from_parser(CPPNode *root) {
    return create_ast_node(root);
}

static const char *node_name(CPPNodeType type) {
    switch (type) {
        case CPP_NODE_PROGRAM: return "PROGRAM";
        case CPP_NODE_DECLARATION: return "DECLARATION";
        case CPP_NODE_ASSIGNMENT: return "ASSIGNMENT";
        case CPP_NODE_FOR_LOOP: return "FOR_LOOP";
        case CPP_NODE_WHILE_LOOP: return "WHILE_LOOP";
        case CPP_NODE_IF: return "IF";
        case CPP_NODE_OUTPUT: return "OUTPUT";
        case CPP_NODE_INPUT: return "INPUT";
        case CPP_NODE_RETURN: return "RETURN";
        case CPP_NODE_EXPRESSION: return "EXPRESSION";
        case CPP_NODE_BLOCK: return "BLOCK";
        default: return "UNKNOWN";
    }
}

void cpp_ast_print(CPPASTNode *node, int depth) {
    if (!node) return;

    for (int i = 0; i < depth; i++)
        std::cout << "  ";

    std::cout << "|-- Type: " << node->type
              << " | " << node_name(node->type);

    if (node->value[0])
        std::cout << " | Value: " << node->value;

    std::cout << '\n';

    cpp_ast_print(node->left, depth + 1);
    cpp_ast_print(node->right, depth + 1);
    cpp_ast_print(node->next, depth);
}

void cpp_ast_free(CPPASTNode *node) {
    if (!node) return;

    cpp_ast_free(node->left);
    cpp_ast_free(node->right);
    cpp_ast_free(node->next);

    free(node);
}
