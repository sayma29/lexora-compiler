#ifndef JAVA_AST_H
#define JAVA_AST_H

typedef enum {
    JAVA_NODE_PROGRAM,
    JAVA_NODE_DECLARATION,
    JAVA_NODE_ASSIGNMENT,
    JAVA_NODE_IF,
    JAVA_NODE_WHILE,
    JAVA_NODE_FOR,
    JAVA_NODE_OUTPUT,
    JAVA_NODE_INPUT,
    JAVA_NODE_RETURN,
    JAVA_NODE_EXPRESSION,
    JAVA_NODE_BLOCK
} JavaNodeType;

typedef struct JavaNode {
    JavaNodeType type;
    char value[256];

    struct JavaNode *left;
    struct JavaNode *right;
    struct JavaNode *third;
    struct JavaNode *next;

} JavaNode;

JavaNode *java_create_node(
    JavaNodeType type,
    const char *value,
    JavaNode *left,
    JavaNode *right
);

void java_append_node(
    JavaNode *parent,
    JavaNode *child
);

void java_print_ast(JavaNode *root, int depth);

void java_free_ast(JavaNode *root);

#endif