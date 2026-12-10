
#ifndef C_AST_H
#define C_AST_H

#include "../parser/c_parser.h"

typedef struct CASTNode {
    CNodeType type;
    char value[256];

    struct CASTNode *left;
    struct CASTNode *right;
    struct CASTNode *next;
} CASTNode;

CASTNode *ast_create_node(
    CNodeType type,
    const char *value,
    CASTNode *left,
    CASTNode *right
);

CASTNode *ast_from_parser(CNode *node);

void ast_print(CASTNode *node, int depth);

void ast_free(CASTNode *node);

#endif
