
#ifndef LEXORA_SEMANTIC_H
#define LEXORA_SEMANTIC_H

#include "ast.h"
#include "symbol_table.h"

/*
 * Performs semantic analysis on the AST.
 *
 * Returns:
 * 1 if semantic analysis succeeds.
 * 0 if semantic errors are found.
 */
int semantic_analyze(ASTNode *root, SymbolTable *table);

#endif
