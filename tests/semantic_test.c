
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "symbol_table.h"
#include "semantic.h"
#include "diag.h"

static char *copy_string(const char *str)
{
    char *copy = malloc(strlen(str) + 1);

    if (copy == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    strcpy(copy, str);
    return copy;
}

int main(void)
{
    printf("=== SEMANTIC ANALYZER TEST ===\n");

    SymbolTable *table = symbol_table_create();
    ASTNode *root = ast_create_program();

    printf("\nTest 1: Valid Declaration and Assignment\n");

    ASTNode *decl = ast_create_declaration(
        TYPE_INT, copy_string("x")
    );
    decl->line = 1;
    ast_add_child(root, decl);

    ASTNode *assignment = ast_create_assignment(
        copy_string("x"), ast_create_int_literal(10)
    );
    assignment->line = 2;
    ast_add_child(root, assignment);

    int result = semantic_analyze(root, table);

    printf("Valid declaration and assignment: %s\n",
           result ? "PASS" : "FAIL");

    ast_free(root);
    symbol_table_free(table);

    printf("\nTest 2: Undeclared Variable\n");

    table = symbol_table_create();
    root = ast_create_program();

    assignment = ast_create_assignment(
        copy_string("unknown"), ast_create_int_literal(5)
    );
    assignment->line = 5;
    ast_add_child(root, assignment);

    result = semantic_analyze(root, table);

    printf("Undeclared variable detection: %s\n",
           result ? "FAIL" : "PASS");

    ast_free(root);
    symbol_table_free(table);

    printf("\nTest 3: Type Mismatch\n");

    table = symbol_table_create();
    root = ast_create_program();

    decl = ast_create_declaration(
        TYPE_INT, copy_string("number")
    );
    decl->line = 1;
    ast_add_child(root, decl);

    assignment = ast_create_assignment(
        copy_string("number"), ast_create_bool_literal(1)
    );
    assignment->line = 2;
    ast_add_child(root, assignment);

    result = semantic_analyze(root, table);

    printf("Type mismatch detection: %s\n",
           result ? "FAIL" : "PASS");

    ast_free(root);
    symbol_table_free(table);

    printf("\n=== TEST COMPLETED ===\n");

    return 0;
}
