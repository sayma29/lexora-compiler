
#include <stdio.h>
#include <string.h>
#include "c_symbol_table.h"

void c_symbol_table_init(CSymbolTable *table) {
    table->symbol_count = 0;
    table->scope_count = 1;
    table->current_scope = 0;

    table->scopes[0].scope_id = 0;
    table->scopes[0].parent_scope = -1;
    table->scopes[0].level = 0;
}

int c_enter_scope(CSymbolTable *table) {
    if (table->scope_count >= C_MAX_SCOPES) {
        printf("Error: Maximum scope limit reached.\n");
        return -1;
    }

    int new_scope = table->scope_count++;

    table->scopes[new_scope].scope_id = new_scope;
    table->scopes[new_scope].parent_scope = table->current_scope;
    table->scopes[new_scope].level =
        table->scopes[table->current_scope].level + 1;

    table->current_scope = new_scope;

    return new_scope;
}

void c_exit_scope(CSymbolTable *table) {
    if (table->current_scope == 0) {
        return;
    }

    table->current_scope =
        table->scopes[table->current_scope].parent_scope;
}

CSymbol *c_lookup_current_scope(
    CSymbolTable *table,
    const char *name
) {
    for (int i = table->symbol_count - 1; i >= 0; i--) {
        if (table->symbols[i].scope_level == table->current_scope &&
            strcmp(table->symbols[i].name, name) == 0) {
            return &table->symbols[i];
        }
    }

    return NULL;
}

CSymbol *c_lookup_symbol(
    CSymbolTable *table,
    const char *name
) {
    int scope = table->current_scope;

    while (scope != -1) {
        for (int i = table->symbol_count - 1; i >= 0; i--) {
            if (table->symbols[i].scope_level == scope &&
                strcmp(table->symbols[i].name, name) == 0) {
                return &table->symbols[i];
            }
        }

        scope = table->scopes[scope].parent_scope;
    }

    return NULL;
}

int c_insert_symbol(
    CSymbolTable *table,
    const char *name,
    const char *data_type
) {
    if (c_lookup_current_scope(table, name) != NULL) {
        printf("Semantic Error: Variable '%s' already declared in this scope.\n",
               name);
        return 0;
    }

    if (table->symbol_count >= C_MAX_SYMBOLS) {
        printf("Error: Maximum symbol limit reached.\n");
        return 0;
    }

    CSymbol *symbol = &table->symbols[table->symbol_count++];

    snprintf(symbol->name, sizeof(symbol->name), "%s", name);
    snprintf(symbol->data_type, sizeof(symbol->data_type), "%s", data_type);

    symbol->scope_level = table->current_scope;
    symbol->is_initialized = 0;
    symbol->value = 0;

    return 1;
}

void c_symbol_table_print(CSymbolTable *table) {
    printf("\n========== C SYMBOL TABLE ==========\n");

    printf("%-20s %-12s %-10s %-12s\n",
           "Name", "Data Type", "Scope", "Initialized");

    printf("--------------------------------------------------------\n");

    for (int i = 0; i < table->symbol_count; i++) {
        CSymbol *symbol = &table->symbols[i];

        printf("%-20s %-12s %-10d %-12s\n",
               symbol->name,
               symbol->data_type,
               symbol->scope_level,
               symbol->is_initialized ? "Yes" : "No");
    }

    printf("====================================\n");
}
