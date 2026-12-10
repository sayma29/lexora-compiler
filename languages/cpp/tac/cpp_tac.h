
#ifndef CPP_TAC_H
#define CPP_TAC_H

#include "../parser/cpp_parser.h"

#define CPP_TAC_MAX 1000

typedef struct {
    char operation[32];
    char arg1[256];
    char arg2[256];
    char result[256];
} CPPTACInstruction;

typedef struct {
    CPPTACInstruction instructions[CPP_TAC_MAX];
    int count;
} CPPTACProgram;

void cpp_tac_init(CPPTACProgram *program);
void cpp_generate_tac(CPPNode *root, CPPTACProgram *program);
void cpp_tac_print(CPPTACProgram *program);

#endif
