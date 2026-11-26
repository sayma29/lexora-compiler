
#include <stdio.h>
#include "semantic.h"
#include "diag.h"

/* Check whether a type is numeric */
static int is_numeric(DataType type)
{
    return type == TYPE_INT || type == TYPE_FLOAT;
}

/* Get readable type name */
static const char *type_name(DataType type)
{
    switch (type) {
        case TYPE_INT:   return "int";
        case TYPE_FLOAT: return "float";
        case TYPE_BOOL:  return "bool";
        default:         return "unknown";
    }
}

/* Forward declarations */
static DataType analyze_expression(ASTNode *node, SymbolTable *table);
static void analyze_statement(ASTNode *node, SymbolTable *table);
static void analyze_statement_list(ASTNode *node, SymbolTable *table);

/* Report a semantic error */
static void semantic_error(const char *category, int line,
                           const char *message)
{
    diag_error(PHASE_SEMANTIC, category, line, "%s", message);
}

/* Analyze an expression and determine its data type */
static DataType analyze_expression(ASTNode *node, SymbolTable *table)
{
    if (node == NULL)
        return TYPE_UNKNOWN;

    switch (node->type) {

        case AST_INT_LITERAL:
            return TYPE_INT;

        case AST_FLOAT_LITERAL:
            return TYPE_FLOAT;

        case AST_BOOL_LITERAL:
            return TYPE_BOOL;

        case AST_IDENTIFIER: {
            Symbol *symbol = symbol_table_lookup(
                table, node->data.identifier.name
            );

            if (symbol == NULL) {
                char message[256];

                snprintf(message, sizeof(message),
                         "Undeclared variable '%s'",
                         node->data.identifier.name);

                semantic_error("undeclared", node->line, message);
                return TYPE_UNKNOWN;
            }

            return symbol->type;
        }

        case AST_BINARY: {
            DataType left = analyze_expression(
                node->data.binary.left, table
            );

            DataType right = analyze_expression(
                node->data.binary.right, table
            );

            Operator op = node->data.binary.op;

            if (left == TYPE_UNKNOWN || right == TYPE_UNKNOWN)
                return TYPE_UNKNOWN;

            switch (op) {

                case OP_ADD:
                case OP_SUB:
                case OP_MUL:
                case OP_DIV:
                    if (!is_numeric(left) || !is_numeric(right)) {
                        semantic_error(
                            "invalid_expression",
                            node->line,
                            "Arithmetic operators require numeric operands"
                        );
                        return TYPE_UNKNOWN;
                    }

                    return (left == TYPE_FLOAT || right == TYPE_FLOAT)
                           ? TYPE_FLOAT : TYPE_INT;

                case OP_MOD:
                    if (left != TYPE_INT || right != TYPE_INT) {
                        semantic_error(
                            "invalid_expression",
                            node->line,
                            "Modulo operator requires integer operands"
                        );
                        return TYPE_UNKNOWN;
                    }

                    return TYPE_INT;

                case OP_LT:
                case OP_GT:
                case OP_LE:
                case OP_GE:
                    if (!is_numeric(left) || !is_numeric(right)) {
                        semantic_error(
                            "invalid_expression",
                            node->line,
                            "Relational operators require numeric operands"
                        );
                        return TYPE_UNKNOWN;
                    }

                    return TYPE_BOOL;

                case OP_EQ:
                case OP_NE:
                    if (left != right &&
                        !(is_numeric(left) && is_numeric(right))) {
                        semantic_error(
                            "invalid_expression",
                            node->line,
                            "Equality operators require compatible operands"
                        );
                        return TYPE_UNKNOWN;
                    }

                    return TYPE_BOOL;

                case OP_AND:
                case OP_OR:
                    if (left != TYPE_BOOL || right != TYPE_BOOL) {
                        semantic_error(
                            "invalid_expression",
                            node->line,
                            "Logical operators require boolean operands"
                        );
                        return TYPE_UNKNOWN;
                    }

                    return TYPE_BOOL;

                default:
                    return TYPE_UNKNOWN;
            }
        }

        case AST_UNARY: {
            DataType operand = analyze_expression(
                node->data.unary.operand, table
            );

            if (operand == TYPE_UNKNOWN)
                return TYPE_UNKNOWN;

            if (node->data.unary.op == OP_NOT) {
                if (operand != TYPE_BOOL) {
                    semantic_error(
                        "invalid_expression",
                        node->line,
                        "Logical NOT requires a boolean operand"
                    );
                    return TYPE_UNKNOWN;
                }

                return TYPE_BOOL;
            }

            if (node->data.unary.op == OP_NEG) {
                if (!is_numeric(operand)) {
                    semantic_error(
                        "invalid_expression",
                        node->line,
                        "Unary minus requires a numeric operand"
                    );
                    return TYPE_UNKNOWN;
                }

                return operand;
            }

            return TYPE_UNKNOWN;
        }

        default:
            return TYPE_UNKNOWN;
    }
}

/* Analyze a list of statements */
static void analyze_statement_list(ASTNode *node, SymbolTable *table)
{
    while (node != NULL) {
        analyze_statement(node, table);
        node = node->next;
    }
}

/* Analyze one statement */
static void analyze_statement(ASTNode *node, SymbolTable *table)
{
    if (node == NULL)
        return;

    switch (node->type) {

        case AST_PROGRAM:
            analyze_statement_list(
                node->data.program.first, table
            );
            break;

        case AST_BLOCK:
            symbol_table_enter_scope(table);

            analyze_statement_list(
                node->data.block.statements, table
            );

            symbol_table_exit_scope(table);
            break;

        case AST_DECLARATION: {
            int inserted = symbol_table_insert(
                table,
                node->data.declaration.name,
                node->data.declaration.data_type,
                node->line
            );

            if (!inserted) {
                char message[256];

                snprintf(message, sizeof(message),
                         "Variable '%s' is already declared in this scope",
                         node->data.declaration.name);

                semantic_error(
                    "redeclaration", node->line, message
                );
            }

            break;
        }

        case AST_ASSIGNMENT: {
            Symbol *symbol = symbol_table_lookup(
                table, node->data.assignment.name
            );

            DataType value_type = analyze_expression(
                node->data.assignment.value, table
            );

            if (symbol == NULL) {
                char message[256];

                snprintf(message, sizeof(message),
                         "Assignment to undeclared variable '%s'",
                         node->data.assignment.name);

                semantic_error(
                    "undeclared", node->line, message
                );
            }
            else if (value_type != TYPE_UNKNOWN &&
                     symbol->type != value_type) {
                char message[256];

                snprintf(message, sizeof(message),
                         "Type mismatch in assignment to '%s': "
                         "expected %s but got %s",
                         node->data.assignment.name,
                         type_name(symbol->type),
                         type_name(value_type));

                semantic_error(
                    "type_mismatch", node->line, message
                );
            }

            break;
        }

        case AST_PRINT:
            analyze_expression(
                node->data.print_stmt.expression, table
            );
            break;

        case AST_IF: {
            DataType condition = analyze_expression(
                node->data.if_stmt.condition, table
            );

            if (condition != TYPE_UNKNOWN &&
                condition != TYPE_BOOL) {
                semantic_error(
                    "invalid_condition",
                    node->line,
                    "If condition must have boolean type"
                );
            }

            analyze_statement(node->data.if_stmt.then_branch, table);
            analyze_statement(node->data.if_stmt.else_branch, table);

            break;
        }

        case AST_WHILE: {
            DataType condition = analyze_expression(
                node->data.while_stmt.condition, table
            );

            if (condition != TYPE_UNKNOWN &&
                condition != TYPE_BOOL) {
                semantic_error(
                    "invalid_condition",
                    node->line,
                    "While condition must have boolean type"
                );
            }

            analyze_statement(node->data.while_stmt.body, table);

            break;
        }

        default:
            break;
    }
}

/* Public semantic analysis function */
int semantic_analyze(ASTNode *root, SymbolTable *table)
{
    if (root == NULL || table == NULL)
        return 0;

    int previous_errors = diag_count(PHASE_SEMANTIC);

    analyze_statement(root, table);

    int current_errors = diag_count(PHASE_SEMANTIC);

    return current_errors == previous_errors;
}
