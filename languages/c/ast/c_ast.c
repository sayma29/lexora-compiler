
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "c_ast.h"

CASTNode *ast_create_node(
    CNodeType type,
    const char *value,
    CASTNode *left,
    CASTNode *right
) {
    CASTNode *node = malloc(sizeof(CASTNode));

    if (node == NULL) {
        fprintf(stderr, "AST memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    node->type = type;

    snprintf(node->value, sizeof(node->value), "%s",
             value ? value : "");

    node->left = left;
    node->right = right;
    node->next = NULL;

    return node;
}

CASTNode *ast_from_parser(CNode *node) {
    if (node == NULL) {
        return NULL;
    }

    CASTNode *ast = ast_create_node(
        node->type,
        node->value,
        NULL,
        NULL
    );

    ast->left = ast_from_parser(node->left);
    ast->right = ast_from_parser(node->right);
    ast->next = ast_from_parser(node->next);

    return ast;
}

void ast_print(CASTNode *node, int depth) {
    if (node == NULL) {
        return;
    }

    for (int i = 0; i < depth; i++) {
        printf("  ");
    }

    printf("|-- Type: %d | Value: %s\n",
           node->type, node->value);

    ast_print(node->left, depth + 1);
    ast_print(node->right, depth + 1);
    ast_print(node->next, depth);
}

void ast_free(CASTNode *node) {
    if (node == NULL) {
        return;
    }

    ast_free(node->left);
    ast_free(node->right);
    ast_free(node->next);

    free(node);
}
