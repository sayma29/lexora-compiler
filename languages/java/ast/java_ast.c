#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "java_ast.h"

JavaNode *java_create_node(
    JavaNodeType type,
    const char *value,
    JavaNode *left,
    JavaNode *right
) {
    JavaNode *node = malloc(sizeof(JavaNode));

    if (!node) {
        fprintf(stderr, "Error: AST memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    node->type = type;

    snprintf(
        node->value,
        sizeof(node->value),
        "%s",
        value ? value : ""
    );

    node->left = left;
    node->right = right;
    node->third = NULL;
    node->next = NULL;

    return node;
}

void java_append_node(
    JavaNode *parent,
    JavaNode *child
) {
    if (!parent || !child)
        return;

    JavaNode *current = parent;

    while (current->next) {
        current = current->next;
    }

    current->next = child;
}

void java_print_ast(JavaNode *root, int depth) {
    if (!root)
        return;

    const char *names[] = {
        "PROGRAM",
        "DECLARATION",
        "ASSIGNMENT",
        "IF",
        "WHILE",
        "FOR",
        "OUTPUT",
        "INPUT",
        "RETURN",
        "EXPRESSION",
        "BLOCK"
    };

    for (int i = 0; i < depth; i++)
        printf("  ");

    printf(
        "|-- Type: %d | %s | Value: %s\n",
        root->type,
        names[root->type],
        root->value
    );

    java_print_ast(root->left, depth + 1);
    java_print_ast(root->right, depth + 1);
    java_print_ast(root->third, depth + 1);

    java_print_ast(root->next, depth);
}

void java_free_ast(JavaNode *root) {
    if (!root)
        return;

    java_free_ast(root->left);
    java_free_ast(root->right);
    java_free_ast(root->third);
    java_free_ast(root->next);

    free(root);
}