
#ifndef C_TAC_H
#define C_TAC_H

#include "../parser/c_parser.h"

typedef struct {
    char result[256];
    char arg1[256];
    char op[32];
    char arg2[256];
} CTACInstruction;

typedef struct {
    CTACInstruction instructions[1000];
    int count;
} CTACProgram;

void c_tac_init(CTACProgram *program);

void c_generate_tac(CNode *root, CTACProgram *program);

void c_tac_print(CTACProgram *program);

#endif
