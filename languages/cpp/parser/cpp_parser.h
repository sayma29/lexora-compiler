
#ifndef CPP_PARSER_H
#define CPP_PARSER_H

typedef enum {
    CPP_NODE_PROGRAM,
    CPP_NODE_DECLARATION,
    CPP_NODE_ASSIGNMENT,
    CPP_NODE_FOR_LOOP,
    CPP_NODE_WHILE_LOOP,
    CPP_NODE_IF,
    CPP_NODE_OUTPUT,
    CPP_NODE_INPUT,
    CPP_NODE_RETURN,
    CPP_NODE_EXPRESSION,
    CPP_NODE_BLOCK
} CPPNodeType;

typedef struct CPPNode {
    CPPNodeType type;
    char value[256];
    struct CPPNode *left;
    struct CPPNode *right;
    struct CPPNode *next;
} CPPNode;

CPPNode *cpp_create_node(CPPNodeType type, const char *value);
void cpp_free_tree(CPPNode *node);
void cpp_print_tree(CPPNode *node, int depth);

#endif
