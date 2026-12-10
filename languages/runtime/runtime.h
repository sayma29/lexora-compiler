#ifndef LEXORA_RUNTIME_H
#define LEXORA_RUNTIME_H

#include "../c/tac/c_tac.h"

#define MAX_VARIABLES 500

typedef struct {
    char name[256];
    double value;
    int initialized;
} RuntimeVariable;

typedef struct {
    RuntimeVariable variables[MAX_VARIABLES];
    int count;
} RuntimeEnvironment;

void runtime_init(RuntimeEnvironment *env);

int runtime_set(
    RuntimeEnvironment *env,
    const char *name,
    double value
);

int runtime_get(
    RuntimeEnvironment *env,
    const char *name,
    double *value
);

void runtime_execute(
    RuntimeEnvironment *env,
    CTACProgram *program
);

#endif