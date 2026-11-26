
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "tac.h"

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
    printf("=== TAC GENERATOR CONTROL FLOW TEST ===\n");

    ASTNode *root = ast_create_program();

    /* int x; */
    ast_add_child(root,
        ast_create_declaration(TYPE_INT, copy_string("x")));

    /* x = 10; */
    ast_add_child(root,
        ast_create_assignment(
            copy_string("x"),
            ast_create_int_literal(10)));

    /* if (x > 5) { print x; } else { print 0; } */

    ASTNode *if_condition = ast_create_binary(
        OP_GT,
        ast_create_identifier(copy_string("x")),
        ast_create_int_literal(5)
    );

    ASTNode *then_block = ast_create_block();
    ast_add_child(then_block,
        ast_create_print(
            ast_create_identifier(copy_string("x"))));

    ASTNode *else_block = ast_create_block();
    ast_add_child(else_block,
        ast_create_print(ast_create_int_literal(0)));

    ASTNode *if_node = ast_create_if(
        if_condition,
        then_block,
        else_block
    );

    ast_add_child(root, if_node);

    /* while (x > 0) { x = x - 1; } */

    ASTNode *while_condition = ast_create_binary(
        OP_GT,
        ast_create_identifier(copy_string("x")),
        ast_create_int_literal(0)
    );

    ASTNode *while_block = ast_create_block();

    ast_add_child(while_block,
        ast_create_assignment(
            copy_string("x"),
            ast_create_binary(
                OP_SUB,
                ast_create_identifier(copy_string("x")),
                ast_create_int_literal(1)
            )
        ));

    ASTNode *while_node = ast_create_while(
        while_condition,
        while_block
    );

    ast_add_child(root, while_node);

    /* print x; */
    ast_add_child(root,
        ast_create_print(
            ast_create_identifier(copy_string("x"))));

    TACList *list = tac_create();

    tac_generate(root, list);
    tac_print(list);

    tac_free(list);
    ast_free(root);

    printf("\n=== TEST COMPLETED ===\n");

    return 0;
}
