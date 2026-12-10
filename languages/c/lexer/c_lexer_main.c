#include <stdio.h>

#include "../parser/c_parser.tab.h"
#include "../ast/c_ast.h"
#include "../symbol_table/c_symbol_table.h"
#include "../semantic/c_semantic.h"
#include "../tac/c_tac.h"
#include "../../runtime/runtime.h"

extern CNode *root;
extern FILE *yyin;

int main(int argc, char *argv[]) {
    printf("Lexora C Compiler\n");
    printf("=================\n");

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <source-file>\n", argv[0]);
        return 1;
    }

    yyin = fopen(argv[1], "r");

    if (yyin == NULL) {
        perror("Cannot open source file");
        return 1;
    }

    if (yyparse() != 0) {
        printf("\nSyntax Analysis: FAILED\n");
        fclose(yyin);
        return 1;
    }

    fclose(yyin);

    printf("\nSyntax Analysis: SUCCESS\n");

    printf("\nAbstract Syntax Tree (AST):\n");
    printf("---------------------------\n");

    CASTNode *ast = ast_from_parser(root);
    ast_print(ast, 0);
    ast_free(ast);

    CSymbolTable symbol_table;

    int semantic_success =
        c_semantic_analyze(root, &symbol_table);

    c_symbol_table_print(&symbol_table);

    if (!semantic_success) {
        printf("\nTAC Generation skipped due to semantic errors.\n");
        return 1;
    }

    CTACProgram tac_program;
    c_generate_tac(root, &tac_program);

    c_tac_print(&tac_program);

    RuntimeEnvironment runtime;
    runtime_init(&runtime);

    runtime_execute(&runtime, &tac_program);

    return 0;
}