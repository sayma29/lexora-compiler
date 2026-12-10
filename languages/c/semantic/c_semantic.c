#include <stdio.h>
#include <string.h>
#include "c_semantic.h"

static int semantic_errors = 0;

static const char *get_data_type(const char *type) {
    if (strcmp(type, "int") == 0) return "int";
    if (strcmp(type, "float") == 0) return "float";
    if (strcmp(type, "double") == 0) return "double";
    if (strcmp(type, "char") == 0) return "char";
    return "unknown";
}

static void analyze_node(CNode *node, CSymbolTable *table);

static void analyze_node(CNode *node, CSymbolTable *table) {
    if (node == NULL) return;

    switch (node->type) {

        case C_NODE_PROGRAM:
            analyze_node(node->left, table);
            break;

        case C_NODE_BLOCK:
            c_enter_scope(table);
            analyze_node(node->left, table);
            c_exit_scope(table);
            break;

        case C_NODE_FOR_LOOP: {
            CNode *parts = node->left;

            c_enter_scope(table);

            if (parts != NULL) {
                analyze_node(parts->left, table);
                analyze_node(parts->right, table);
                analyze_node(parts->next, table);
            }

            analyze_node(node->right, table);

            c_exit_scope(table);
            break;
        }

        case C_NODE_DECLARATION: {
            char *separator = strchr(node->value, ' ');
            char variable_name[256] = "";
            char data_type[32] = "";

            if (separator != NULL) {
                size_t length = (size_t)(separator - node->value);

                if (length >= sizeof(data_type)) {
                    length = sizeof(data_type) - 1;
                }

                strncpy(data_type, node->value, length);
                data_type[length] = '\0';

                snprintf(variable_name, sizeof(variable_name),
                         "%s", separator + 1);
            } else {
                snprintf(variable_name, sizeof(variable_name),
                         "%s", node->value);
            }

            if (!c_insert_symbol(table, variable_name,
                                 get_data_type(data_type))) {
                printf("Semantic Error: Variable '%s' already declared.\n",
                       variable_name);
                semantic_errors++;
            }

            if (node->left != NULL) {
                CSymbol *symbol = c_lookup_symbol(table, variable_name);
                if (symbol != NULL) symbol->is_initialized = 1;
                analyze_node(node->left, table);
            }
            break;
        }

        case C_NODE_ASSIGNMENT: {
            if (strcmp(node->value, "++") == 0 ||
                strcmp(node->value, "--") == 0) {

                if (node->left != NULL) {
                    const char *name = node->left->value;
                    CSymbol *symbol = c_lookup_symbol(table, name);

                    if (symbol == NULL) {
                        printf("Semantic Error: Variable '%s' is not declared.\n",
                               name);
                        semantic_errors++;
                    } else {
                        symbol->is_initialized = 1;
                    }
                }

                break;
            }

            CSymbol *symbol = c_lookup_symbol(table, node->value);

            if (symbol == NULL) {
                printf("Semantic Error: Variable '%s' is not declared.\n",
                       node->value);
                semantic_errors++;
            } else {
                symbol->is_initialized = 1;
            }

            analyze_node(node->left, table);
            analyze_node(node->right, table);
            break;
        }

        case C_NODE_INPUT: {
            CSymbol *symbol = c_lookup_symbol(table, node->value);

            if (symbol == NULL) {
                printf("Semantic Error: Variable '%s' is not declared.\n",
                       node->value);
                semantic_errors++;
            } else {
                symbol->is_initialized = 1;
            }

            break;
        }

        case C_NODE_EXPRESSION:
            if (node->value[0] != '\0' &&
                ((node->value[0] >= 'a' && node->value[0] <= 'z') ||
                 (node->value[0] >= 'A' && node->value[0] <= 'Z') ||
                 node->value[0] == '_')) {

                CSymbol *symbol = c_lookup_symbol(table, node->value);

                if (symbol == NULL) {
                    printf("Semantic Error: Variable '%s' is not declared.\n",
                           node->value);
                    semantic_errors++;
                }
            }

            analyze_node(node->left, table);
            analyze_node(node->right, table);
            break;

        default:
            analyze_node(node->left, table);
            analyze_node(node->right, table);
            break;
    }

    analyze_node(node->next, table);
}

int c_semantic_analyze(CNode *root, CSymbolTable *table) {
    semantic_errors = 0;
    c_symbol_table_init(table);

    analyze_node(root, table);

    printf("\n========== SEMANTIC ANALYSIS ==========\n");

    if (semantic_errors == 0) {
        printf("Semantic Analysis: SUCCESS\n");
    } else {
        printf("Semantic Analysis: FAILED\n");
        printf("Total errors: %d\n", semantic_errors);
    }

    printf("=======================================\n");

    return semantic_errors == 0;
}