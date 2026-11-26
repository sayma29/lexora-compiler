
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "semantic.h"
#include "symbol_table.h"
#include "tac.h"
#include "diag.h"

extern FILE *yyin;
extern int yylineno;
extern ASTNode *ast_root;

int yyparse(void);

/* Display semantic errors */
static void print_semantic_errors(void)
{
    int count = 0;

    printf("\nSemantic Errors:\n");
    printf("----------------\n");

    for (int i = 0; i < g_nerrors; i++) {
        if (g_errors[i].phase == NULL ||
            strcmp(g_errors[i].phase, PHASE_SEMANTIC) != 0) {
            continue;
        }

        printf("Line %d: %s\n",
               g_errors[i].line,
               g_errors[i].message);

        count++;
    }

    if (count == 0) {
        printf("No semantic errors found.\n");
    }
}

/* Main compiler driver */
int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    yyin = fopen(argv[1], "r");

    if (yyin == NULL) {
        perror("Error opening input file");
        return 1;
    }

    yylineno = 1;

    printf("Lexora Compiler\n");
    printf("---------------\n");

    /* Phase 1: Parsing */
    int result = yyparse();

    fclose(yyin);

    if (result != 0) {
        printf("\nParsing failed due to syntax errors.\n");
        ast_free(ast_root);
        ast_root = NULL;
        return 1;
    }

    printf("\nParsing successful!\n");

    /* Phase 2: AST */
    printf("\nAbstract Syntax Tree (AST):\n");
    printf("--------------------------\n");

    ast_print(ast_root, 0);

    /* Phase 3: Symbol Table */
    SymbolTable *table = symbol_table_create();

    if (table == NULL) {
        fprintf(stderr, "Error: Could not create Symbol Table.\n");
        ast_free(ast_root);
        ast_root = NULL;
        return 1;
    }

    /* Phase 4: Semantic Analysis */
    printf("\nSemantic Analysis:\n");
    printf("------------------\n");

    int semantic_ok = semantic_analyze(ast_root, table);

    if (semantic_ok) {
        printf("Semantic analysis successful!\n");
    } else {
        printf("Semantic analysis failed.\n");
        print_semantic_errors();
    }

    /* Display Symbol Table */
    printf("\nSymbol Table:\n");
    printf("-------------\n");

    symbol_table_print(table);

    /* Phase 5: TAC Generation */
    if (semantic_ok) {
        printf("\nTAC Generation:\n");
        printf("---------------\n");

        TACList *tac = tac_create();

        if (tac == NULL) {
            fprintf(stderr, "Error: Could not create TAC list.\n");

            symbol_table_free(table);
            ast_free(ast_root);
            ast_root = NULL;

            return 1;
        }

        tac_generate(ast_root, tac);
        tac_print(tac);

        tac_free(tac);

        printf("\nCompilation completed successfully!\n");
    } else {
        printf("\nTAC generation skipped due to semantic errors.\n");
    }

    /* Cleanup */
    symbol_table_free(table);
    ast_free(ast_root);
    ast_root = NULL;

    return semantic_ok ? 0 : 1;
}
