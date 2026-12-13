#include <stdio.h>
#include <string.h>

#include "java_tac.h"

static int temp_count = 0;
static int label_count = 0;

static int new_temp(void) {
    return ++temp_count;
}

static int new_label(void) {
    return ++label_count;
}

static void generate_expression(JavaNode *node, char *result) {
    if (!node) {
        snprintf(result, 256, "0");
        return;
    }

    if (!node->left && !node->right) {
        snprintf(result, 256, "%s", node->value);
        return;
    }

    char left[256] = "";
    char right[256] = "";

    generate_expression(node->left, left);

    if (node->right) {
        generate_expression(node->right, right);
    }

    if (strcmp(node->value, "UMINUS") == 0) {
        int temp = new_temp();
        snprintf(result, 256, "t%d", temp);
        printf("    %s = -%s\n", result, left);
        return;
    }

    if (strcmp(node->value, "!") == 0) {
        int temp = new_temp();
        snprintf(result, 256, "t%d", temp);
        printf("    %s = !%s\n", result, left);
        return;
    }

    int temp = new_temp();
    snprintf(result, 256, "t%d", temp);

    printf("    %s = %s %s %s\n",
           result, left, node->value, right);
}

static void generate_node(JavaNode *node);

static void generate_assignment(JavaNode *node) {
    if (!node) return;

    if (strcmp(node->value, "INCREMENT") == 0 ||
        strcmp(node->value, "DECREMENT") == 0) {

        char *name = node->left ? node->left->value : "";

        int temp = new_temp();

        if (strcmp(node->value, "INCREMENT") == 0) {
            printf("    t%d = %s + 1\n", temp, name);
        } else {
            printf("    t%d = %s - 1\n", temp, name);
        }

        printf("    %s = t%d\n", name, temp);
        return;
    }

    char result[256];
    generate_expression(node->left, result);

    printf("    %s = %s\n", node->value, result);
}

static void generate_block(JavaNode *node) {
    if (!node) return;
    generate_node(node->left);
}

static void generate_node(JavaNode *node) {
    if (!node) return;

    switch (node->type) {

        case JAVA_NODE_PROGRAM:
            printf("\n========== JAVA THREE ADDRESS CODE ==========\n");
            generate_node(node->left);
            break;

        case JAVA_NODE_BLOCK:
            generate_block(node);
            break;

        case JAVA_NODE_DECLARATION: {
            char declaration[256];
            char type[64];
            char name[192];

            snprintf(declaration, sizeof(declaration),
                     "%s", node->value);

            type[0] = '\0';
            name[0] = '\0';

            sscanf(declaration, "%63s %191s", type, name);

            printf("    DECLARE %s %s\n", type, name);

            if (node->left) {
                char result[256];
                generate_expression(node->left, result);
                printf("    %s = %s\n", name, result);
            }
            break;
        }

        case JAVA_NODE_ASSIGNMENT:
            generate_assignment(node);
            break;

        case JAVA_NODE_OUTPUT: {
            char result[256];
            generate_expression(node->left, result);
            printf("    %s %s\n",
                   strcmp(node->value, "PRINTLN") == 0
                       ? "PRINTLN" : "PRINT",
                   result);
            break;
        }

        case JAVA_NODE_RETURN: {
            if (node->left) {
                char result[256];
                generate_expression(node->left, result);
                printf("    RETURN %s\n", result);
            } else {
                printf("    RETURN\n");
            }
            break;
        }

        case JAVA_NODE_IF: {
            int else_label = new_label();
            int end_label = new_label();
            char condition[256];

            generate_expression(node->left, condition);

            printf("    IF_FALSE %s GOTO L%d\n",
                   condition, else_label);

            generate_block(node->right);

            if (node->third) {
                printf("    GOTO L%d\n", end_label);
                printf("L%d:\n", else_label);
                generate_block(node->third);
                printf("L%d:\n", end_label);
            } else {
                printf("L%d:\n", else_label);
            }
            break;
        }

        case JAVA_NODE_WHILE: {
            int start_label = new_label();
            int end_label = new_label();
            char condition[256];

            printf("L%d:\n", start_label);

            if (node->left) {
                generate_expression(node->left, condition);
                printf("    IF_FALSE %s GOTO L%d\n",
                       condition, end_label);
            }

            generate_block(node->right);

            printf("    GOTO L%d\n", start_label);
            printf("L%d:\n", end_label);
            break;
        }

        case JAVA_NODE_FOR: {
            int start_label = new_label();
            int end_label = new_label();
            char condition[256];

            if (node->left) {
                generate_node(node->left);
            }

            printf("L%d:\n", start_label);

            if (node->right) {
                generate_expression(node->right, condition);
                printf("    IF_FALSE %s GOTO L%d\n",
                       condition, end_label);
            }

            if (node->third) {
                generate_block(node->third);

                if (node->third->right) {
                    generate_node(node->third->right);
                }
            }

            printf("    GOTO L%d\n", start_label);
            printf("L%d:\n", end_label);
            break;
        }

        default:
            break;
    }

    generate_node(node->next);
}

void java_generate_tac(JavaNode *root) {
    temp_count = 0;
    label_count = 0;

    if (!root) {
        printf("TAC Error: Empty AST\n");
        return;
    }

    generate_node(root);

    printf("=============================================\n");
}
