
#include <iostream>
#include <cstdlib>
#include <cstring>
#include "../parser/cpp_parser.h"
#include "../symbol_table/cpp_symbol_table.h"
#include "cpp_semantic.h"

static int errors = 0;

static bool is_number(const char *value) {
    if (!value || !*value) return false;
    char *end = nullptr;
    std::strtod(value, &end);
    return end && *end == '\0';
}

static void check_expression(CPPNode *node, CPPSymbolTable *table) {
    if (!node) return;

    if (node->type == CPP_NODE_EXPRESSION &&
        node->value[0] &&
        !is_number(node->value) &&
        std::strcmp(node->value, "true") != 0 &&
        std::strcmp(node->value, "false") != 0 &&
        std::strcmp(node->value, "NEG") != 0 &&
        std::strcmp(node->value, "!") != 0 &&
        std::strcmp(node->value, "+") != 0 &&
        std::strcmp(node->value, "-") != 0 &&
        std::strcmp(node->value, "*") != 0 &&
        std::strcmp(node->value, "/") != 0 &&
        std::strcmp(node->value, "%") != 0 &&
        std::strcmp(node->value, "==") != 0 &&
        std::strcmp(node->value, "!=") != 0 &&
        std::strcmp(node->value, ">") != 0 &&
        std::strcmp(node->value, "<") != 0 &&
        std::strcmp(node->value, ">=") != 0 &&
        std::strcmp(node->value, "<=") != 0 &&
        std::strcmp(node->value, "&&") != 0 &&
        std::strcmp(node->value, "||") != 0) {

        if (!cpp_lookup_symbol(table, node->value)) {
            std::cerr << "Semantic Error: Undeclared variable '"
                      << node->value << "'\n";
            errors++;
        }
    }

    check_expression(node->left, table);
    check_expression(node->right, table);
}

static void analyze_node(CPPNode *node, CPPSymbolTable *table) {
    if (!node) return;

    switch (node->type) {
        case CPP_NODE_PROGRAM:
            analyze_node(node->left, table);
            break;

        case CPP_NODE_BLOCK:
            cpp_enter_scope(table);
            analyze_node(node->left, table);
            cpp_exit_scope(table);
            break;

        case CPP_NODE_DECLARATION: {
            CPPNode *identifier = node->left;
            while (identifier && identifier->next)
                identifier = identifier->next;

            if (identifier && identifier->value[0]) {
                if (!cpp_insert_symbol(table, identifier->value, node->value)) {
                    std::cerr << "Semantic Error: Duplicate declaration of '"
                              << identifier->value << "'\n";
                    errors++;
                }
            }

            if (node->left && node->left != identifier)
                check_expression(node->left, table);
            break;
        }

        case CPP_NODE_ASSIGNMENT:
            if (!cpp_lookup_symbol(table, node->value)) {
                std::cerr << "Semantic Error: Undeclared variable '"
                          << node->value << "'\n";
                errors++;
            }
            check_expression(node->left, table);
            break;

        case CPP_NODE_INPUT:
            if (!cpp_lookup_symbol(table, node->value)) {
                std::cerr << "Semantic Error: Input variable '"
                          << node->value << "' is not declared\n";
                errors++;
            }
            break;

        case CPP_NODE_IF:
        case CPP_NODE_WHILE_LOOP:
        case CPP_NODE_FOR_LOOP:
        case CPP_NODE_OUTPUT:
        case CPP_NODE_RETURN:
        case CPP_NODE_EXPRESSION:
            check_expression(node->left, table);
            analyze_node(node->right, table);
            break;

        default:
            break;
    }

    analyze_node(node->next, table);
}

int cpp_semantic_analyze(CPPNode *root, CPPSymbolTable *table) {
    errors = 0;
    cpp_symbol_table_init(table);

    std::cout << "\nSemantic Analysis\n";
    std::cout << "-----------------\n";

    analyze_node(root, table);

    if (errors == 0) {
        std::cout << "Semantic Analysis: SUCCESS\n";
        return 1;
    }

    std::cout << "Semantic Analysis: FAILED ("
              << errors << " error(s))\n";
    return 0;
}
