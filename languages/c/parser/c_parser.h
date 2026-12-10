
#ifndef C_PARSER_H
#define C_PARSER_H

typedef enum {
    C_NODE_PROGRAM,
    C_NODE_DECLARATION,
    C_NODE_ASSIGNMENT,
    C_NODE_FOR_LOOP,
    C_NODE_WHILE_LOOP,
    C_NODE_IF,
    C_NODE_PRINT,
    C_NODE_INPUT,
    C_NODE_RETURN,
    C_NODE_EXPRESSION,
    C_NODE_BLOCK
} CNodeType;

typedef struct CNode {
    CNodeType type;
    char value[256];
    struct CNode *left;
    struct CNode *right;
    struct CNode *next;
} CNode;

#endif
