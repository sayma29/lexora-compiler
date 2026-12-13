#ifndef CPP_SYMBOL_TABLE_H
#define CPP_SYMBOL_TABLE_H

#define CPP_MAX_SYMBOLS 500
#define CPP_MAX_SCOPES 100
#define CPP_MAX_TOTAL_SYMBOLS 5000

typedef struct {
    char name[256];
    char data_type[32];
    int scope_level;
    int initialized;
} CPPSymbol;

typedef struct {
    CPPSymbol symbols[CPP_MAX_SYMBOLS];
    int count;
} CPPScope;

typedef struct {
    CPPScope scopes[CPP_MAX_SCOPES];
    int current_scope;

    // Stores all declarations for final Symbol Table display.
    CPPSymbol history[CPP_MAX_TOTAL_SYMBOLS];
    int history_count;

} CPPSymbolTable;

void cpp_symbol_table_init(CPPSymbolTable *table);

void cpp_enter_scope(CPPSymbolTable *table);

void cpp_exit_scope(CPPSymbolTable *table);

int cpp_insert_symbol(
    CPPSymbolTable *table,
    const char *name,
    const char *data_type
);

CPPSymbol *cpp_lookup_symbol(
    CPPSymbolTable *table,
    const char *name
);

void cpp_symbol_table_print(CPPSymbolTable *table);

#endif