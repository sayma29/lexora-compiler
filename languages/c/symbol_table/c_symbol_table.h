
#ifndef C_SYMBOL_TABLE_H
#define C_SYMBOL_TABLE_H

#define C_MAX_SYMBOLS 500
#define C_MAX_SCOPES 100

typedef struct {
    char name[256];
    char data_type[32];
    int scope_level;
    int is_initialized;
    double value;
} CSymbol;

typedef struct {
    int scope_id;
    int parent_scope;
    int level;
} CScope;

typedef struct {
    CSymbol symbols[C_MAX_SYMBOLS];
    CScope scopes[C_MAX_SCOPES];

    int symbol_count;
    int scope_count;
    int current_scope;
} CSymbolTable;

void c_symbol_table_init(CSymbolTable *table);

int c_enter_scope(CSymbolTable *table);

void c_exit_scope(CSymbolTable *table);

int c_insert_symbol(
    CSymbolTable *table,
    const char *name,
    const char *data_type
);

CSymbol *c_lookup_symbol(
    CSymbolTable *table,
    const char *name
);

CSymbol *c_lookup_current_scope(
    CSymbolTable *table,
    const char *name
);

void c_symbol_table_print(CSymbolTable *table);

#endif
