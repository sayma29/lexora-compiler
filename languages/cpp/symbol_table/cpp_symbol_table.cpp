
#include <iostream>
#include <cstring>
#include "cpp_symbol_table.h"

void cpp_symbol_table_init(CPPSymbolTable *table) {
    table->current_scope = 0;

    for (int i = 0; i < CPP_MAX_SCOPES; i++)
        table->scopes[i].count = 0;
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
    CPPScope *scope = &table->scopes[table->current_scope];

    for (int i = 0; i < scope->count; i++) {
        if (strcmp(scope->symbols[i].name, name) == 0)
            return 0;
    }

    if (scope->count >= CPP_MAX_SYMBOLS)
        return 0;

    CPPSymbol *symbol = &scope->symbols[scope->count++];

    snprintf(symbol->name, sizeof(symbol->name), "%s", name);
    snprintf(symbol->data_type, sizeof(symbol->data_type), "%s", data_type);

    symbol->scope_level = table->current_scope;
    symbol->initialized = 0;

    return 1;
}

CPPSymbol *cpp_lookup_symbol(
    CPPSymbolTable *table,
    const char *name
) {
    for (int level = table->current_scope; level >= 0; level--) {
        CPPScope *scope = &table->scopes[level];

        for (int i = 0; i < scope->count; i++) {
            if (strcmp(scope->symbols[i].name, name) == 0)
                return &scope->symbols[i];
        }
    }

    return nullptr;
}

void cpp_symbol_table_print(CPPSymbolTable *table) {
    std::cout << "\nSymbol Table\n";
    std::cout << "------------------------------------------\n";
    std::cout << "Name\t\tType\t\tScope\n";
    std::cout << "------------------------------------------\n";

    for (int level = 0; level <= table->current_scope; level++) {
        CPPScope *scope = &table->scopes[level];

        for (int i = 0; i < scope->count; i++) {
            CPPSymbol *symbol = &scope->symbols[i];

            std::cout << symbol->name << "\t\t"
                      << symbol->data_type << "\t\t"
                      << symbol->scope_level << '\n';
        }
    }

    std::cout << "------------------------------------------\n";
}
