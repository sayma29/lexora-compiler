#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "java_semantic.h"

static void semantic_error(JavaSemantic *semantic, const char *message) {
    fprintf(stderr, "Java Semantic Error: %s\n", message);
    semantic->has_error = 1;
}

static int is_data_type(const char *type) {
    return strcmp(type, "int") == 0 ||
           strcmp(type, "float") == 0 ||
           strcmp(type, "double") == 0 ||
           strcmp(type, "boolean") == 0 ||
           strcmp(type, "char") == 0 ||
           strcmp(type, "String") == 0;
}

static void analyze_expression(JavaSemantic *semantic, JavaNode *node) {
    if (!node) return;

    if (node->type == JAVA_NODE_EXPRESSION) {
        char first = node->value[0];

        if ((first >= 'a' && first <= 'z') ||
            (first >= 'A' && first <= 'Z') || first == '_') {

            if (strcmp(node->value, "true") != 0 &&
                strcmp(node->value, "false") != 0 &&
                strcmp(node->value, "null") != 0) {

                JavaSymbol *symbol = java_lookup_symbol(
                    &semantic->symbol_table, node->value
                );

                if (!symbol) {
                    char message[300];
                    snprintf(message, sizeof(message),
                             "Undeclared variable '%s'", node->value);
                    semantic_error(semantic, message);
                } else if (!symbol->is_initialized) {
                    char message[300];
                    snprintf(message, sizeof(message),
                             "Variable '%s' may not be initialized",
                             node->value);
                    semantic_error(semantic, message);
                }
            }
        }
    }

    analyze_expression(semantic, node->left);
    analyze_expression(semantic, node->right);
    analyze_expression(semantic, node->third);
}

static void analyze_node(JavaSemantic *semantic, JavaNode *node);

static void analyze_block(JavaSemantic *semantic, JavaNode *block) {
    if (!block) return;

    java_enter_scope(&semantic->symbol_table);
    analyze_node(semantic, block->left);
    java_exit_scope(&semantic->symbol_table);
}

static void analyze_node(JavaSemantic *semantic, JavaNode *node) {
    if (!node) return;

    switch (node->type) {
        case JAVA_NODE_PROGRAM:
            analyze_node(semantic, node->left);
            break;

        case JAVA_NODE_BLOCK:
            analyze_block(semantic, node);
            break;

        case JAVA_NODE_DECLARATION: {
            char type[64] = "";
            char name[256] = "";

            char *space = strchr(node->value, ' ');

            if (!space) {
                semantic_error(semantic, "Invalid declaration");
                break;
            }

            size_t length = (size_t)(space - node->value);
            if (length >= sizeof(type))
                length = sizeof(type) - 1;

            strncpy(type, node->value, length);
            type[length] = '\0';

            snprintf(name, sizeof(name), "%s", space + 1);
            name[strcspn(name, " \t")] = '\0';

            if (!is_data_type(type)) {
                semantic_error(semantic, "Unknown data type");
                break;
            }

            if (!java_insert_symbol(
                    &semantic->symbol_table, name, type)) {
                semantic->has_error = 1;
                break;
            }

            JavaSymbol *symbol = java_lookup_symbol(
                &semantic->symbol_table, name
            );

            if (node->left) {
                analyze_expression(semantic, node->left);

                if (symbol)
                    symbol->is_initialized = 1;
                java_update_symbol_history(&semantic->symbol_table, symbol);
            }
            break;
        }

        case JAVA_NODE_ASSIGNMENT: {
            if (strcmp(node->value, "INCREMENT") == 0 ||
                strcmp(node->value, "DECREMENT") == 0) {

                const char *name =
                    node->left ? node->left->value : "";

                JavaSymbol *symbol = java_lookup_symbol(
                    &semantic->symbol_table, name
                );

                if (!symbol) {
                    char message[300];
                    snprintf(message, sizeof(message),
                             "Undeclared variable '%s'", name);
                    semantic_error(semantic, message);
                } else if (!symbol->is_initialized) {
                    char message[300];
                    snprintf(message, sizeof(message),
                             "Variable '%s' may not be initialized",
                             name);
                    semantic_error(semantic, message);
                }
            } else {
                JavaSymbol *symbol = java_lookup_symbol(
                    &semantic->symbol_table, node->value
                );

                if (!symbol) {
                    char message[300];
                    snprintf(message, sizeof(message),
                             "Assignment to undeclared variable '%s'",
                             node->value);
                    semantic_error(semantic, message);
                } else {
                    analyze_expression(semantic, node->left);
                    symbol->is_initialized = 1;
                java_update_symbol_history(&semantic->symbol_table, symbol);
                }
            }
            break;
        }

        case JAVA_NODE_IF:
            analyze_expression(semantic, node->left);
            analyze_block(semantic, node->right);
            analyze_block(semantic, node->third);
            break;

        case JAVA_NODE_WHILE:
            analyze_expression(semantic, node->left);
            analyze_block(semantic, node->right);
            break;

        case JAVA_NODE_FOR:
            java_enter_scope(&semantic->symbol_table);

            analyze_node(semantic, node->left);
            analyze_expression(semantic, node->right);

            if (node->third) {
                analyze_block(semantic, node->third);
                analyze_node(semantic, node->third->right);
            }

            java_exit_scope(&semantic->symbol_table);
            break;

        case JAVA_NODE_OUTPUT:
        case JAVA_NODE_RETURN:
            analyze_expression(semantic, node->left);
            break;

        default:
            analyze_expression(semantic, node);
            break;
    }

    analyze_node(semantic, node->next);
}

void java_semantic_init(JavaSemantic *semantic) {
    if (!semantic) return;

    memset(semantic, 0, sizeof(JavaSemantic));
    java_symbol_table_init(&semantic->symbol_table);
}

int java_analyze(JavaSemantic *semantic, JavaNode *root) {
    if (!semantic || !root) return 0;

    semantic->has_error = 0;
    analyze_node(semantic, root);

    java_symbol_table_print(&semantic->symbol_table);

    if (semantic->has_error) {
        printf("\nSemantic Analysis: FAILED\n");
        return 0;
    }

    printf("\nSemantic Analysis: SUCCESS\n");
    return 1;
}
