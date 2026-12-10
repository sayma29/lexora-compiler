
#include <stdio.h>
#include "c_symbol_table.h"

int main(void) {
    CSymbolTable table;

    c_symbol_table_init(&table);

    printf("Lexora C Symbol Table Test\n");
    printf("--------------------------\n");

    c_insert_symbol(&table, "n", "int");
    c_insert_symbol(&table, "price", "float");

    printf("\nEntering inner scope...\n");

    c_enter_scope(&table);

    c_insert_symbol(&table, "i", "int");

    printf("\nLooking up parent scope variable 'n':\n");

    if (c_lookup_symbol(&table, "n")) {
        printf("Variable 'n' found in parent scope.\n");
    }

    printf("\nLeaving inner scope...\n");

    c_exit_scope(&table);

    printf("\nSymbol Table:");
    c_symbol_table_print(&table);

    return 0;
}
