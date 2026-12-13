#include <stdio.h>
#include <stdlib.h>

#include "parser/java_parser.h"
#include "parser/java_parser.tab.h"
#include "semantic/java_semantic.h"
#include "tac/java_tac.h"

extern FILE *yyin;
extern int yylex(void);
extern int yylineno;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: java_compiler.exe <source_file.java>\n");
        return 1;
    }

    yyin = fopen(argv[1], "r");
    if (!yyin) {
        perror("Unable to open Java source file");
        return 1;
    }

    printf("=======================================\n");
    printf("       LEXORA JAVA COMPILER\n");
    printf("=======================================\n\n");

    printf("[1] Lexical Analysis\n");
    int token_count = 0;
    int token;

    while ((token = yylex()) != 0) {
        if (token == JAVA_UNKNOWN) {
            printf("Lexical Analysis: FAILED\n");
            fclose(yyin);
            return 1;
        }
        token_count++;
    }

    printf("Lexical Analysis: SUCCESS (%d tokens)\n\n", token_count);
    rewind(yyin);
    yylineno = 1;

    printf("[2] Syntax Analysis\n");
    java_root = NULL;
    if (java_parse() != 0) {
        printf("Syntax Analysis: FAILED\n");
        fclose(yyin);
        return 1;
    }
    printf("Syntax Analysis: SUCCESS\n\n");

    fclose(yyin);

    printf("[3] Abstract Syntax Tree\n");
    java_print_ast(java_root, 0);
    printf("\n");

    printf("[4] Semantic Analysis\n");
    JavaSemantic semantic;
    java_semantic_init(&semantic);

    if (!java_analyze(&semantic, java_root)) {
        printf("\nCompilation stopped due to semantic errors.\n");
        java_free_ast(java_root);
        return 1;
    }

    printf("\n[5] Three Address Code\n");
    java_generate_tac(java_root);

    printf("\nJava Compilation Analysis: SUCCESS\n");
    java_free_ast(java_root);
    return 0;
}
