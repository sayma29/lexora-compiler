#include <stdio.h>
#include <string.h>

#include "java_symbol_table.h"

void java_symbol_table_init(JavaSymbolTable *table) {
    if (!table) return;

    memset(table, 0, sizeof(JavaSymbolTable));
    table->scope_level = 0;

    table->scopes[0].start = 0;
    table->scopes[0].count = 0;
}

void java_enter_scope(JavaSymbolTable *table) {
    if (!table) return;

    if (table->scope_level + 1 >= JAVA_MAX_SCOPES) {
        fprintf(stderr, "Java Symbol Table: Maximum scopes reached\n");
        return;
    }

    table->scope_level++;

    table->scopes[table->scope_level].start =
        table->symbol_count;

    table->scopes[table->scope_level].count = 0;
}

void java_exit_scope(JavaSymbolTable *table) {
    if (!table || table->scope_level <= 0) return;

    JavaScope *scope = &table->scopes[table->scope_level];

    table->symbol_count = scope->start;
    scope->count = 0;

    table->scope_level--;
}

JavaSymbol *java_lookup_symbol(
    JavaSymbolTable *table,
    const char *name
) {
    if (!table || !name) return NULL;

    for (int i = table->symbol_count - 1; i >= 0; i--) {
        if (strcmp(table->symbols[i].name, name) == 0) {
            return &table->symbols[i];
        }
    }

    return NULL;
}

int java_insert_symbol(
    JavaSymbolTable *table,
    const char *name,
    const char *type
) {
    if (!table || !name || !type) return 0;

    if (java_lookup_symbol(table, name)) {
        fprintf(
            stderr,
            "Java Semantic Error: Redeclaration of '%s'\n",
            name
        );
        return 0;
    }

    if (table->symbol_count >= JAVA_MAX_SYMBOLS ||
        table->history_count >= JAVA_MAX_SYMBOLS) {
        fprintf(stderr, "Java Symbol Table: Maximum symbols reached\n");
        return 0;
    }

    JavaSymbol *symbol = &table->symbols[table->symbol_count];

    snprintf(symbol->name, sizeof(symbol->name), "%s", name);
    snprintf(symbol->type, sizeof(symbol->type), "%s", type);

    symbol->scope_level = table->scope_level;
    symbol->is_initialized = 0;

    table->history[table->history_count++] = *symbol;

    table->symbol_count++;
    table->scopes[table->scope_level].count++;

    return 1;
}

void java_update_symbol_history(JavaSymbolTable *table, JavaSymbol *symbol) {
    if (!table || !symbol) return;
    for (int i = 0; i < table->history_count; i++) {
        if (strcmp(table->history[i].name, symbol->name) == 0 &&
            table->history[i].scope_level == symbol->scope_level) {
            table->history[i].is_initialized = symbol->is_initialized;
        }
    }
}

void java_symbol_table_print(JavaSymbolTable *table) {
    if (!table) return;

    printf("\n========== JAVA SYMBOL TABLE ==========\n");
    printf("%-20s %-12s %-12s %-12s\n",
           "Name", "Type", "Scope", "Initialized");

    printf("---------------------------------------"
           "----------------\n");

    for (int i = 0; i < table->history_count; i++) {
        JavaSymbol *symbol = &table->history[i];

        printf(
            "%-20s %-12s %-12d %-12s\n",
            symbol->name,
            symbol->type,
            symbol->scope_level,
            symbol->is_initialized ? "Yes" : "No"
        );
    }

    printf("=======================================\n");
}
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