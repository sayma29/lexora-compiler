
#ifndef CPP_AST_H
#define CPP_AST_H

#include "../parser/cpp_parser.h"

typedef struct CPPASTNode {
    CPPNodeType type;
    char value[256];
    struct CPPASTNode *left;
    struct CPPASTNode *right;
    struct CPPASTNode *next;
} CPPASTNode;

CPPASTNode *cpp_ast_from_parser(CPPNode *root);
void cpp_ast_print(CPPASTNode *node, int depth);
void cpp_ast_free(CPPASTNode *node);

#endif
