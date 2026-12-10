
#include <iostream>
#include <cstdio>
#include <cstring>
#include "cpp_tac.h"

static int label_counter = 0;
static int temp_counter = 0;

static void emit(CPPTACProgram *program,
                 const char *op,
                 const char *arg1,
                 const char *arg2,
                 const char *result) {
    if (program->count >= CPP_TAC_MAX) return;

    CPPTACInstruction *instruction =
        &program->instructions[program->count++];

    snprintf(instruction->operation, sizeof(instruction->operation), "%s", op);
    snprintf(instruction->arg1, sizeof(instruction->arg1), "%s", arg1 ? arg1 : "");
    snprintf(instruction->arg2, sizeof(instruction->arg2), "%s", arg2 ? arg2 : "");
    snprintf(instruction->result, sizeof(instruction->result), "%s", result ? result : "");
}

static void generate_expression(CPPNode *node, CPPTACProgram *program) {
    if (!node) return;

    if (!node->left && !node->right) {
        emit(program, "VALUE", node->value, "", "");
        return;
    }

    generate_expression(node->left, program);
    generate_expression(node->right, program);

    char temp[32];
    snprintf(temp, sizeof(temp), "t%d", ++temp_counter);

    emit(program, node->value, "left", "right", temp);
}

static void generate_node(CPPNode *node, CPPTACProgram *program) {
    if (!node) return;

    switch (node->type) {
        case CPP_NODE_PROGRAM:
        case CPP_NODE_BLOCK:
            generate_node(node->left, program);
            break;

        case CPP_NODE_DECLARATION:
            emit(program, "DECLARE", node->value, "", "");
            if (node->left)
                generate_expression(node->left, program);
            break;

        case CPP_NODE_ASSIGNMENT:
            generate_expression(node->left, program);
            emit(program, "ASSIGN", "expression", "", node->value);
            break;

        case CPP_NODE_INPUT:
            emit(program, "INPUT", "", "", node->value);
            break;

        case CPP_NODE_OUTPUT:
            emit(program, "PRINT", node->value, "", "");
            generate_expression(node->left, program);
            break;

        case CPP_NODE_IF: {
            char label[32];
            snprintf(label, sizeof(label), "L%d", ++label_counter);
            generate_expression(node->left, program);
            emit(program, "IF_FALSE_GOTO", "condition", "", label);
            generate_node(node->right, program);
            emit(program, "LABEL", label, "", "");
            break;
        }

        case CPP_NODE_WHILE_LOOP: {
            char start[32], end[32];
            snprintf(start, sizeof(start), "L%d", ++label_counter);
            snprintf(end, sizeof(end), "L%d", ++label_counter);

            emit(program, "LABEL", start, "", "");
            generate_expression(node->left, program);
            emit(program, "IF_FALSE_GOTO", "condition", "", end);
            generate_node(node->right, program);
            emit(program, "GOTO", start, "", "");
            emit(program, "LABEL", end, "", "");
            break;
        }

        case CPP_NODE_FOR_LOOP:
            emit(program, "FOR_BEGIN", "", "", "");
            generate_node(node->left, program);
            generate_node(node->right, program);
            emit(program, "FOR_END", "", "", "");
            break;

        case CPP_NODE_RETURN:
            emit(program, "RETURN", "", "", "");
            break;

        default:
            break;
    }

    generate_node(node->next, program);
}

void cpp_tac_init(CPPTACProgram *program) {
    program->count = 0;
    label_counter = 0;
    temp_counter = 0;
}

void cpp_generate_tac(CPPNode *root, CPPTACProgram *program) {
    cpp_tac_init(program);
    generate_node(root, program);
}

void cpp_tac_print(CPPTACProgram *program) {
    std::cout << "\nThree Address Code (TAC)\n";
    std::cout << "------------------------\n";

    for (int i = 0; i < program->count; i++) {
        CPPTACInstruction *in = &program->instructions[i];

        std::cout << i + 1 << ". ";

        if (std::strcmp(in->operation, "VALUE") == 0)
            std::cout << in->arg1;
        else if (std::strcmp(in->operation, "LABEL") == 0)
            std::cout << in->arg1 << ":";
        else if (std::strcmp(in->operation, "GOTO") == 0)
            std::cout << "GOTO " << in->arg1;
        else if (std::strcmp(in->operation, "DECLARE") == 0)
            std::cout << "DECLARE " << in->arg1;
        else if (std::strcmp(in->operation, "ASSIGN") == 0)
            std::cout << in->result << " = " << in->arg1;
        else if (std::strcmp(in->operation, "INPUT") == 0)
            std::cout << "INPUT " << in->result;
        else if (std::strcmp(in->operation, "PRINT") == 0)
            std::cout << "PRINT " << in->arg1;
        else if (std::strcmp(in->operation, "IF_FALSE_GOTO") == 0)
            std::cout << "IF_FALSE " << in->arg1 << " GOTO " << in->result;
        else
            std::cout << in->operation;

        std::cout << '\n';
    }
}
