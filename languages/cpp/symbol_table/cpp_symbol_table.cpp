#include <iostream>
#include <cstring>
#include <cstdio>

#include "cpp_symbol_table.h"

void cpp_symbol_table_init(CPPSymbolTable *table) {

    table->current_scope = 0;
    table->history_count = 0;

    for (int i = 0; i < CPP_MAX_SCOPES; i++) {
        table->scopes[i].count = 0;
    }
}

void cpp_enter_scope(CPPSymbolTable *table) {

    if (table->current_scope < CPP_MAX_SCOPES - 1) {

        table->current_scope++;

        table->scopes[table->current_scope].count = 0;
    }
}

void cpp_exit_scope(CPPSymbolTable *table) {

    if (table->current_scope > 0) {

        table->scopes[table->current_scope].count = 0;

        table->current_scope--;
    }
}

int cpp_insert_symbol(
    CPPSymbolTable *table,
    const char *name,
    const char *data_type
) {

    CPPScope *scope =
        &table->scopes[table->current_scope];

    // Check duplicate declaration in current scope.
    for (int i = 0; i < scope->count; i++) {

        if (strcmp(scope->symbols[i].name, name) == 0) {
            return 0;
        }
    }

    if (scope->count >= CPP_MAX_SYMBOLS) {
        return 0;
    }

    if (table->history_count >= CPP_MAX_TOTAL_SYMBOLS) {
        return 0;
    }

    // Create symbol.
    CPPSymbol *symbol =
        &scope->symbols[scope->count++];

    snprintf(
        symbol->name,
        sizeof(symbol->name),
        "%s",
        name
    );

    snprintf(
        symbol->data_type,
        sizeof(symbol->data_type),
        "%s",
        data_type
    );

    symbol->scope_level = table->current_scope;
    symbol->initialized = 0;

    // Save permanent copy for Symbol Table display.
    table->history[table->history_count++] = *symbol;

    return 1;
}

CPPSymbol *cpp_lookup_symbol(
    CPPSymbolTable *table,
    const char *name
) {

    // Search only currently active scopes.
    for (
        int level = table->current_scope;
        level >= 0;
        level--
    ) {

        CPPScope *scope = &table->scopes[level];

        for (int i = 0; i < scope->count; i++) {

            if (strcmp(scope->symbols[i].name, name) == 0) {
                return &scope->symbols[i];
            }
        }
    }

    return nullptr;
}

void cpp_symbol_table_print(CPPSymbolTable *table) {

    std::cout << "\nSymbol Table\n";

    std::cout
        << "------------------------------------------------\n";

    std::cout
        << "Name\t\tType\t\tScope\n";

    std::cout
        << "------------------------------------------------\n";

    // Print all declarations, including completed scopes.
    for (int i = 0; i < table->history_count; i++) {

        CPPSymbol *symbol = &table->history[i];

        std::cout
            << symbol->name << "\t\t"
            << symbol->data_type << "\t\t"
            << symbol->scope_level << '\n';
    }

    std::cout
        << "------------------------------------------------\n";
}