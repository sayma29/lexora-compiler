
#ifndef LEXORA_TAC_H
#define LEXORA_TAC_H

#include "ast.h"

/* Represents one Three Address Code instruction */
typedef struct TACInstruction {
    char *result;
    char *arg1;
    char *op;
    char *arg2;
    struct TACInstruction *next;
} TACInstruction;

/* TAC instruction list */
typedef struct TACList {
    TACInstruction *first;
    TACInstruction *last;
    int temp_count;
    int label_count;
} TACList;

/* TAC generator functions */
TACList *tac_create(void);

void tac_generate(ASTNode *root, TACList *list);

void tac_print(TACList *list);

void tac_free(TACList *list);

#endif
