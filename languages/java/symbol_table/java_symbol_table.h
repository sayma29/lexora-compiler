#ifndef JAVA_SYMBOL_TABLE_H
#define JAVA_SYMBOL_TABLE_H

#define JAVA_MAX_SYMBOLS 1000
#define JAVA_MAX_SCOPES 100

typedef struct {
    char name[256];
    char type[64];
    int scope_level;
    int is_initialized;
} JavaSymbol;

typedef struct {
    int start;
    int count;
} JavaScope;

typedef struct {
    JavaSymbol symbols[JAVA_MAX_SYMBOLS];
    JavaSymbol history[JAVA_MAX_SYMBOLS];

    JavaScope scopes[JAVA_MAX_SCOPES];

    int symbol_count;
    int history_count;
    int scope_level;
} JavaSymbolTable;

void java_symbol_table_init(JavaSymbolTable *table);

void java_enter_scope(JavaSymbolTable *table);

void java_exit_scope(JavaSymbolTable *table);

int java_insert_symbol(
    JavaSymbolTable *table,
    const char *name,
    const char *type
);

JavaSymbol *java_lookup_symbol(
    JavaSymbolTable *table,
    const char *name
);

void java_update_symbol_history(JavaSymbolTable *table, JavaSymbol *symbol);
void java_symbol_table_print(JavaSymbolTable *table);

#endif
