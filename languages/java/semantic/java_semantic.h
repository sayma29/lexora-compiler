#ifndef JAVA_SEMANTIC_H
#define JAVA_SEMANTIC_H

#include "../ast/java_ast.h"
#include "../symbol_table/java_symbol_table.h"

typedef struct {
    JavaSymbolTable symbol_table;
    int has_error;
} JavaSemantic;

void java_semantic_init(JavaSemantic *semantic);
int java_analyze(JavaSemantic *semantic, JavaNode *root);

#endif
