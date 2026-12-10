
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "c_tac.h"

static int temp_count;
static int label_count;

static void new_temp(char *buffer) {
    snprintf(buffer, 256, "t%d", ++temp_count);
}

static void new_label(char *buffer) {
    snprintf(buffer, 256, "L%d", ++label_count);
}

static void emit(
    CTACProgram *program,
    const char *result,
    const char *arg1,
    const char *op,
    const char *arg2
) {
    if (program->count >= 1000) {
        fprintf(stderr, "TAC instruction limit reached.\n");
        return;
    }

    CTACInstruction *instruction =
        &program->instructions[program->count++];

    snprintf(instruction->result, sizeof(instruction->result),
             "%s", result ? result : "");
    snprintf(instruction->arg1, sizeof(instruction->arg1),
             "%s", arg1 ? arg1 : "");
    snprintf(instruction->op, sizeof(instruction->op),
             "%s", op ? op : "");
    snprintf(instruction->arg2, sizeof(instruction->arg2),
             "%s", arg2 ? arg2 : "");
}

static void generate_expression(
    CNode *node,
    CTACProgram *program,
    char *result
) {
    if (node == NULL) {
        result[0] = '\0';
        return;
    }

    if (node->left == NULL && node->right == NULL) {
        snprintf(result, 256, "%s", node->value);
        return;
    }

    char left[256];
    char right[256];
    char temp[256];

    generate_expression(node->left, program, left);
    generate_expression(node->right, program, right);

    if (strcmp(node->value, "NEG") == 0) {
        new_temp(temp);
        emit(program, temp, "0", "-", left);
        snprintf(result, 256, "%s", temp);
        return;
    }

    new_temp(temp);
    emit(program, temp, left, node->value, right);
    snprintf(result, 256, "%s", temp);
}

static void generate_node(CNode *node, CTACProgram *program) {
    if (node == NULL) return;

    switch (node->type) {

        case C_NODE_PROGRAM:
        case C_NODE_BLOCK:
            generate_node(node->left, program);
            break;

        case C_NODE_DECLARATION: {
            char variable_name[256];
            const char *separator = strchr(node->value, ' ');

            if (separator != NULL) {
                snprintf(variable_name, sizeof(variable_name),
                         "%s", separator + 1);
            } else {
                snprintf(variable_name, sizeof(variable_name),
                         "%s", node->value);
            }

            if (node->left != NULL) {
                char value[256];
                generate_expression(node->left, program, value);
                emit(program, variable_name, value, "=", "");
            }
            break;
        }

        case C_NODE_ASSIGNMENT: {
            if (strcmp(node->value, "++") == 0 ||
                strcmp(node->value, "--") == 0) {

                if (node->left != NULL) {
                    const char *variable = node->left->value;
                    const char *operator =
                        strcmp(node->value, "++") == 0 ? "+" : "-";

                    emit(program, variable, variable, operator, "1");
                }
            } else {
                char value[256];
                generate_expression(node->left, program, value);
                emit(program, node->value, value, "=", "");
            }
            break;
        }

        case C_NODE_PRINT: {
            char value[256] = "";

            if (node->left != NULL) {
                generate_expression(node->left, program, value);
            }

            emit(program, "PRINT", node->value, "PRINT", value);
            break;
        }

        case C_NODE_INPUT:
            emit(program, "INPUT", node->value, "INPUT", "");
            break;

        case C_NODE_RETURN: {
            char value[256] = "";

            if (node->left != NULL) {
                generate_expression(node->left, program, value);
            }

            emit(program, "RETURN", value, "RETURN", "");
            break;
        }

        case C_NODE_IF: {
            char condition[256];
            char false_label[256];
            char end_label[256];

            generate_expression(node->left, program, condition);
            new_label(false_label);

            int has_else =
                node->right != NULL &&
                node->right->type == C_NODE_BLOCK &&
                strcmp(node->right->value, "THEN") == 0 &&
                node->right->right != NULL;

            if (has_else) {
                new_label(end_label);
            }

            emit(program, false_label, condition, "IF_FALSE", "");

            if (node->right != NULL &&
                node->right->type == C_NODE_BLOCK &&
                strcmp(node->right->value, "THEN") == 0) {

                generate_node(node->right->left, program);

                if (has_else) {
                    emit(program, end_label, "", "GOTO", "");
                }

                emit(program, false_label, "", "LABEL", "");

                generate_node(node->right->right, program);

                if (has_else) {
                    emit(program, end_label, "", "LABEL", "");
                }
            } else {
                generate_node(node->right, program);
                emit(program, false_label, "", "LABEL", "");
            }

            break;
        }

        case C_NODE_WHILE_LOOP: {
            char start_label[256];
            char end_label[256];
            char condition[256];

            new_label(start_label);
            new_label(end_label);

            emit(program, start_label, "", "LABEL", "");

            generate_expression(node->left, program, condition);
            emit(program, end_label, condition, "IF_FALSE", "");

            generate_node(node->right, program);

            emit(program, start_label, "", "GOTO", "");
            emit(program, end_label, "", "LABEL", "");
            break;
        }

        case C_NODE_FOR_LOOP: {
            CNode *parts = node->left;

            if (parts != NULL) {
                generate_node(parts->left, program);
            }

            char start_label[256];
            char end_label[256];
            char condition[256];

            new_label(start_label);
            new_label(end_label);

            emit(program, start_label, "", "LABEL", "");

            if (parts != NULL && parts->right != NULL) {
                generate_expression(parts->right, program, condition);
                emit(program, end_label, condition, "IF_FALSE", "");
            }

            generate_node(node->right, program);

            if (parts != NULL) {
                generate_node(parts->next, program);
            }

            emit(program, start_label, "", "GOTO", "");
            emit(program, end_label, "", "LABEL", "");
            break;
        }

        default:
            generate_node(node->left, program);
            generate_node(node->right, program);
            break;
    }

    generate_node(node->next, program);
}

void c_tac_init(CTACProgram *program) {
    program->count = 0;
    temp_count = 0;
    label_count = 0;
}

void c_generate_tac(CNode *root, CTACProgram *program) {
    c_tac_init(program);
    generate_node(root, program);
}

void c_tac_print(CTACProgram *program) {
    printf("\n========== THREE ADDRESS CODE ==========\n");

    for (int i = 0; i < program->count; i++) {
        CTACInstruction *instruction =
            &program->instructions[i];

        if (strcmp(instruction->op, "LABEL") == 0) {
            printf("%s:\n", instruction->result);
        }
        else if (strcmp(instruction->op, "GOTO") == 0) {
            printf("    GOTO %s\n", instruction->result);
        }
        else if (strcmp(instruction->op, "IF_FALSE") == 0) {
            printf("    IF_FALSE %s GOTO %s\n",
                   instruction->arg1, instruction->result);
        }
        else if (strcmp(instruction->op, "=") == 0) {
            printf("    %s = %s\n",
                   instruction->result, instruction->arg1);
        }
        else if (strcmp(instruction->op, "PRINT") == 0) {
            printf("    PRINT %s %s\n",
                   instruction->arg1, instruction->arg2);
        }
        else if (strcmp(instruction->op, "INPUT") == 0) {
            printf("    INPUT %s\n", instruction->arg1);
        }
        else if (strcmp(instruction->op, "RETURN") == 0) {
            printf("    RETURN %s\n", instruction->arg1);
        }
        else {
            printf("    %s = %s %s %s\n",
                   instruction->result,
                   instruction->arg1,
                   instruction->op,
                   instruction->arg2);
        }
    }

    printf("========================================\n");
}
