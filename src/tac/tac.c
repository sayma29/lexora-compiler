
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tac.h"

/* Copy a string safely */
static char *copy_string(const char *str)
{
    if (str == NULL)
        str = "";

    char *copy = malloc(strlen(str) + 1);

    if (copy == NULL) {
        fprintf(stderr, "TAC memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }

    strcpy(copy, str);
    return copy;
}

/* Create TAC list */
TACList *tac_create(void)
{
    TACList *list = calloc(1, sizeof(TACList));

    if (list == NULL) {
        fprintf(stderr, "TAC list allocation failed.\n");
        exit(EXIT_FAILURE);
    }

    return list;
}

/* Create temporary variable */
static char *new_temp(TACList *list)
{
    char name[32];

    snprintf(name, sizeof(name), "t%d", ++list->temp_count);

    return copy_string(name);
}

/* Create label */
static char *new_label(TACList *list)
{
    char name[32];

    snprintf(name, sizeof(name), "L%d", ++list->label_count);

    return copy_string(name);
}

/* Get operator text */
static const char *get_operator(Operator op)
{
    switch (op) {
        case OP_ADD: return "+";
        case OP_SUB: return "-";
        case OP_MUL: return "*";
        case OP_DIV: return "/";
        case OP_MOD: return "%";
        case OP_LT:  return "<";
        case OP_GT:  return ">";
        case OP_LE:  return "<=";
        case OP_GE:  return ">=";
        case OP_EQ:  return "==";
        case OP_NE:  return "!=";
        case OP_AND: return "&&";
        case OP_OR:  return "||";
        default:     return "?";
    }
}

/* Add TAC instruction */
static void add_instruction(TACList *list,
                            const char *result,
                            const char *arg1,
                            const char *op,
                            const char *arg2)
{
    TACInstruction *instruction = malloc(sizeof(TACInstruction));

    if (instruction == NULL) {
        fprintf(stderr, "TAC instruction allocation failed.\n");
        exit(EXIT_FAILURE);
    }

    instruction->result = copy_string(result);
    instruction->arg1 = copy_string(arg1);
    instruction->op = copy_string(op);
    instruction->arg2 = copy_string(arg2);
    instruction->next = NULL;

    if (list->first == NULL)
        list->first = instruction;
    else
        list->last->next = instruction;

    list->last = instruction;
}

/* Generate TAC for expressions */
static char *generate_expression(ASTNode *node, TACList *list)
{
    if (node == NULL)
        return copy_string("0");

    char buffer[64];

    switch (node->type) {

        case AST_INT_LITERAL:
            snprintf(buffer, sizeof(buffer), "%d",
                     node->data.int_literal.value);
            return copy_string(buffer);

        case AST_FLOAT_LITERAL:
            snprintf(buffer, sizeof(buffer), "%g",
                     node->data.float_literal.value);
            return copy_string(buffer);

        case AST_BOOL_LITERAL:
            return copy_string(
                node->data.bool_literal.value ? "true" : "false"
            );

        case AST_IDENTIFIER:
            return copy_string(node->data.identifier.name);

        case AST_BINARY: {
            char *left = generate_expression(
                node->data.binary.left, list
            );

            char *right = generate_expression(
                node->data.binary.right, list
            );

            char *temp = new_temp(list);

            add_instruction(
                list,
                temp,
                left,
                get_operator(node->data.binary.op),
                right
            );

            free(left);
            free(right);

            return temp;
        }

        case AST_UNARY: {
            char *operand = generate_expression(
                node->data.unary.operand, list
            );

            char *temp = new_temp(list);

            const char *op =
                node->data.unary.op == OP_NOT
                ? "unary!"
                : "unary-";

            add_instruction(list, temp, operand, op, "");

            free(operand);

            return temp;
        }

        default:
            return copy_string("0");
    }
}

/* Generate TAC for statements */
static void generate_statement(ASTNode *node, TACList *list)
{
    if (node == NULL)
        return;

    switch (node->type) {

        case AST_PROGRAM: {
            ASTNode *current = node->data.program.first;

            while (current != NULL) {
                generate_statement(current, list);
                current = current->next;
            }
            break;
        }

        case AST_BLOCK: {
            ASTNode *current = node->data.block.statements;

            while (current != NULL) {
                generate_statement(current, list);
                current = current->next;
            }
            break;
        }

        case AST_DECLARATION:
            break;

        case AST_ASSIGNMENT: {
            char *value = generate_expression(
                node->data.assignment.value, list
            );

            add_instruction(
                list,
                node->data.assignment.name,
                value,
                "=",
                ""
            );

            free(value);
            break;
        }

        case AST_PRINT: {
            char *value = generate_expression(
                node->data.print_stmt.expression, list
            );

            add_instruction(list, "print", value, "print", "");

            free(value);
            break;
        }

        case AST_IF: {
            char *condition = generate_expression(
                node->data.if_stmt.condition, list
            );

            char *else_label = new_label(list);

            add_instruction(
                list, else_label, condition, "ifFalse", ""
            );

            generate_statement(node->data.if_stmt.then_branch, list);

            if (node->data.if_stmt.else_branch != NULL) {

                char *end_label = new_label(list);

                add_instruction(
                    list, "", end_label, "goto", ""
                );

                add_instruction(
                    list, else_label, "", "label", ""
                );

                generate_statement(
                    node->data.if_stmt.else_branch, list
                );

                add_instruction(
                    list, end_label, "", "label", ""
                );

                free(end_label);

            } else {
                add_instruction(
                    list, else_label, "", "label", ""
                );
            }

            free(condition);
            free(else_label);
            break;
        }

        case AST_WHILE: {
            char *start_label = new_label(list);
            char *end_label = new_label(list);

            add_instruction(
                list, start_label, "", "label", ""
            );

            char *condition = generate_expression(
                node->data.while_stmt.condition, list
            );

            add_instruction(
                list, end_label, condition, "ifFalse", ""
            );

            generate_statement(
                node->data.while_stmt.body, list
            );

            add_instruction(
                list, "", start_label, "goto", ""
            );

            add_instruction(
                list, end_label, "", "label", ""
            );

            free(condition);
            free(start_label);
            free(end_label);
            break;
        }

        default:
            break;
    }
}

/* Public TAC generation function */
void tac_generate(ASTNode *root, TACList *list)
{
    if (root == NULL || list == NULL)
        return;

    generate_statement(root, list);
}

/* Print TAC instructions */
void tac_print(TACList *list)
{
    if (list == NULL)
        return;

    printf("\n========== THREE ADDRESS CODE ==========\n");

    TACInstruction *current = list->first;

    while (current != NULL) {

        if (strcmp(current->op, "label") == 0) {
            printf("%s:\n", current->result);
        }

        else if (strcmp(current->op, "goto") == 0) {
            printf("goto %s\n", current->arg1);
        }

        else if (strcmp(current->op, "ifFalse") == 0) {
            printf("ifFalse %s goto %s\n",
                   current->arg1,
                   current->result);
        }

        else if (strcmp(current->op, "=") == 0) {
            printf("%s = %s\n",
                   current->result,
                   current->arg1);
        }

        else if (strcmp(current->op, "print") == 0) {
            printf("print %s\n", current->arg1);
        }

        else if (strcmp(current->op, "unary!") == 0) {
            printf("%s = !%s\n",
                   current->result,
                   current->arg1);
        }

        else if (strcmp(current->op, "unary-") == 0) {
            printf("%s = -%s\n",
                   current->result,
                   current->arg1);
        }

        else {
            printf("%s = %s %s %s\n",
                   current->result,
                   current->arg1,
                   current->op,
                   current->arg2);
        }

        current = current->next;
    }

    printf("========================================\n");
}

/* Free TAC memory */
void tac_free(TACList *list)
{
    if (list == NULL)
        return;

    TACInstruction *current = list->first;

    while (current != NULL) {
        TACInstruction *next = current->next;

        free(current->result);
        free(current->arg1);
        free(current->op);
        free(current->arg2);
        free(current);

        current = next;
    }

    free(list);
}
