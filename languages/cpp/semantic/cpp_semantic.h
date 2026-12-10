
#ifndef CPP_SEMANTIC_H
#define CPP_SEMANTIC_H

#include "../parser/cpp_parser.h"
#include "../symbol_table/cpp_symbol_table.h"

int cpp_semantic_analyze(CPPNode *root, CPPSymbolTable *table);

#endif
