
#include <iostream>
#include <cstdio>
#include <cstring>
#include <string>

#include "cpp_tac.h"

static int label_counter = 0;
static int temp_counter = 0;

static void emit(CPPTACProgram *program,
                 const char *op,
                 const char *arg1,
                 const char *arg2,
                 const char *result) {
    if (!program || program->count >= CPP_TAC_MAX) return;

    CPPTACInstruction *instruction =
        &program->instructions[program->count++];

    snprintf(instruction->operation, sizeof(instruction->operation),
             "%s", op ? op : "");
    snprintf(instruction->arg1, sizeof(instruction->arg1),
             "%s", arg1 ? arg1 : "");
    snprintf(instruction->arg2, sizeof(instruction->arg2),
             "%s", arg2 ? arg2 : "");
    snprintf(instruction->result, sizeof(instruction->result),
             "%s", result ? result : "");
}

static std::string new_temp() {
    return "t" + std::to_string(++temp_counter);
}

static std::string new_label() {
    return "L" + std::to_string(++label_counter);
}

static std::string generate_expression(
    CPPNode *node,
    CPPTACProgram *program
) {
    if (!node) return "";

    if (!node->left && !node->right) {
        return node->value;
    }

    std::string left =
        generate_expression(node->left, program);

    std::string right =
        generate_expression(node->right, program);

    if (strcmp(node->value, "++") == 0 ||
        strcmp(node->value, "--") == 0) {

        std::string operation =
            strcmp(node->value, "++") == 0 ? "+" : "-";

        std::string temp = new_temp();

        emit(program, operation.c_str(),
             left.c_str(), "1", temp.c_str());

        emit(program, "ASSIGN",
             temp.c_str(), "", left.c_str());

        return left;
    }

    if (strcmp(node->value, "NEG") == 0) {
        std::string temp = new_temp();

        emit(program, "NEG",
             left.c_str(), "", temp.c_str());

        return temp;
    }

    if (strcmp(node->value, "!") == 0) {
        std::string temp = new_temp();

        emit(program, "NOT",
             left.c_str(), "", temp.c_str());

        return temp;
    }

    std::string temp = new_temp();

    emit(program, node->value,
         left.c_str(), right.c_str(), temp.c_str());

    return temp;
}

static void generate_node(CPPNode *node, CPPTACProgram *program);

static void generate_for_loop(
    CPPNode *node,
    CPPTACProgram *program
) {
    CPPNode *initialization = node->left;
    CPPNode *condition = node->right;
    CPPNode *update = condition ? condition->next : nullptr;
    CPPNode *body = update ? update->next : nullptr;

    if (initialization) {
        CPPNode *saved_next = initialization->next;
        initialization->next = nullptr;

        generate_node(initialization, program);

        initialization->next = saved_next;
    }

    std::string start = new_label();
    std::string end = new_label();

    emit(program, "LABEL", start.c_str(), "", "");

    if (condition) {
        std::string condition_value =
            generate_expression(condition, program);

        emit(program, "IF_FALSE_GOTO",
             condition_value.c_str(), "", end.c_str());
    }

    if (body) {
        CPPNode *saved_next = body->next;
        body->next = nullptr;

        generate_node(body, program);

        body->next = saved_next;
    }

    if (update) {
        CPPNode *saved_next = update->next;
        update->next = nullptr;

        generate_node(update, program);

        update->next = saved_next;
    }

    emit(program, "GOTO", start.c_str(), "", "");
    emit(program, "LABEL", end.c_str(), "", "");
}

static void generate_node(CPPNode *node, CPPTACProgram *program) {
    if (!node) return;

    switch (node->type) {

        case CPP_NODE_PROGRAM:
        case CPP_NODE_BLOCK:
            generate_node(node->left, program);
            break;

        case CPP_NODE_DECLARATION: {
            CPPNode *identifier = node->right;

            if (identifier) {
                emit(program, "DECLARE",
                     node->value, "", identifier->value);

                if (node->left) {
                    std::string value =
                        generate_expression(node->left, program);

                    emit(program, "ASSIGN",
                         value.c_str(), "", identifier->value);
                }
            }
            break;
        }

        case CPP_NODE_ASSIGNMENT: {
            std::string value =
                generate_expression(node->left, program);

            emit(program, "ASSIGN",
                 value.c_str(), "", node->value);
            break;
        }

        case CPP_NODE_INPUT:
            emit(program, "INPUT", "", "", node->value);
            break;

        case CPP_NODE_OUTPUT: {
            if (node->left) {
                std::string value =
                    generate_expression(node->left, program);

                emit(program, "PRINT", value.c_str(), "", "");
            } else {
                emit(program, "PRINT", node->value, "", "");
            }
            break;
        }

        case CPP_NODE_IF: {
            std::string condition =
                generate_expression(node->left, program);

            std::string end = new_label();

            emit(program, "IF_FALSE_GOTO",
                 condition.c_str(), "", end.c_str());

            CPPNode *then_block = node->right;
            CPPNode *else_block =
                then_block ? then_block->next : nullptr;

            if (then_block) {
                then_block->next = nullptr;
                generate_node(then_block, program);
                then_block->next = else_block;
            }

            if (else_block) {
                std::string after_else = new_label();

                emit(program, "GOTO",
                     after_else.c_str(), "", "");

                emit(program, "LABEL", end.c_str(), "", "");

                generate_node(else_block, program);

                emit(program, "LABEL",
                     after_else.c_str(), "", "");
            } else {
                emit(program, "LABEL", end.c_str(), "", "");
            }
            break;
        }

        case CPP_NODE_WHILE_LOOP: {
            std::string start = new_label();
            std::string end = new_label();

            emit(program, "LABEL", start.c_str(), "", "");

            std::string condition =
                generate_expression(node->left, program);

            emit(program, "IF_FALSE_GOTO",
                 condition.c_str(), "", end.c_str());

            generate_node(node->right, program);

            emit(program, "GOTO", start.c_str(), "", "");
            emit(program, "LABEL", end.c_str(), "", "");
            break;
        }

        case CPP_NODE_FOR_LOOP:
            generate_for_loop(node, program);
            break;

        case CPP_NODE_RETURN: {
            std::string value =
                generate_expression(node->left, program);

            emit(program, "RETURN", value.c_str(), "", "");
            break;
        }

        case CPP_NODE_EXPRESSION:
            if (strcmp(node->value, "++") == 0 ||
                strcmp(node->value, "--") == 0) {
                generate_expression(node, program);
            }
            break;

        default:
            break;
    }

    generate_node(node->next, program);
}

void cpp_tac_init(CPPTACProgram *program) {
    if (!program) return;

    program->count = 0;
    label_counter = 0;
    temp_counter = 0;
}

void cpp_generate_tac(CPPNode *root, CPPTACProgram *program) {
    if (!program) return;

    cpp_tac_init(program);
    generate_node(root, program);
}

void cpp_tac_print(CPPTACProgram *program) {
    if (!program) return;

    std::cout << "\nThree Address Code (TAC)\n";
    std::cout << "------------------------\n";

    for (int i = 0; i < program->count; i++) {
        CPPTACInstruction *in = &program->instructions[i];

        std::cout << i + 1 << ". ";

        if (strcmp(in->operation, "LABEL") == 0) {
            std::cout << in->arg1 << ":";

        } else if (strcmp(in->operation, "GOTO") == 0) {
            std::cout << "GOTO " << in->arg1;

        } else if (strcmp(in->operation, "DECLARE") == 0) {
            std::cout << "DECLARE "
                      << in->arg1 << " " << in->result;

        } else if (strcmp(in->operation, "ASSIGN") == 0) {
            std::cout << in->result << " = " << in->arg1;

        } else if (strcmp(in->operation, "INPUT") == 0) {
            std::cout << "INPUT " << in->result;

        } else if (strcmp(in->operation, "PRINT") == 0) {
            std::cout << "PRINT " << in->arg1;

        } else if (strcmp(in->operation, "IF_FALSE_GOTO") == 0) {
            std::cout << "IF_FALSE "
                      << in->arg1 << " GOTO " << in->result;

        } else if (strcmp(in->operation, "RETURN") == 0) {
            std::cout << "RETURN " << in->arg1;

        } else if (strcmp(in->operation, "NEG") == 0 ||
                   strcmp(in->operation, "NOT") == 0) {
            std::cout << in->result << " = "
                      << in->operation << " " << in->arg1;

        } else {
            std::cout << in->result << " = "
                      << in->arg1 << " "
                      << in->operation << " "
                      << in->arg2;
        }

        std::cout << '\n';
    }
}
