
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../parser/c_parser.h"
#include "../symbol_table/c_symbol_table.h"
#include "c_semantic.h"

static CNode *make_node(
    CNodeType type,
    const char *value,
    CNode *left,
    CNode *right
) {
    CNode *node = calloc(1, sizeof(CNode));

    if (node == NULL) {
        exit(EXIT_FAILURE);
    }

    node->type = type;
    snprintf(node->value, sizeof(node->value), "%s", value);
    node->left = left;
    node->right = right;

    return node;
}

int main(void) {
    CSymbolTable table;

    CNode *program =
        make_node(C_NODE_PROGRAM, "PROGRAM", NULL, NULL);

    CNode *declaration =
        make_node(C_NODE_DECLARATION, "int number",
                  make_node(C_NODE_EXPRESSION, "10", NULL, NULL),
                  NULL);

    CNode *assignment =
        make_node(C_NODE_ASSIGNMENT, "number",
                  make_node(C_NODE_EXPRESSION, "20", NULL, NULL),
                  NULL);

    CNode *undeclared =
        make_node(C_NODE_ASSIGNMENT, "unknown",
                  make_node(C_NODE_EXPRESSION, "5", NULL, NULL),
                  NULL);

    program->left = declaration;
    declaration->next = assignment;
    assignment->next = undeclared;

    printf("Lexora C Semantic Analyzer Test\n");
    printf("--------------------------------\n");

    int result = c_semantic_analyze(program, &table);

    c_symbol_table_print(&table);

    printf("\nTest Result: %s\n",
           result ? "SUCCESS" : "ERRORS DETECTED");

    return 0;
}
