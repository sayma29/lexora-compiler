
#ifndef C_SEMANTIC_H
#define C_SEMANTIC_H

#include "../parser/c_parser.h"
#include "../symbol_table/c_symbol_table.h"

int c_semantic_analyze(CNode *root, CSymbolTable *table);

#endif
