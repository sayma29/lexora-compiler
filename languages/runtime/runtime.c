#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "runtime.h"

void runtime_init(RuntimeEnvironment *env) {
    env->count = 0;
}

static int find_variable(RuntimeEnvironment *env, const char *name) {
    for (int i = 0; i < env->count; i++) {
        if (strcmp(env->variables[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

int runtime_set(RuntimeEnvironment *env, const char *name, double value) {
    int index = find_variable(env, name);

    if (index == -1) {
        if (env->count >= MAX_VARIABLES) {
            fprintf(stderr, "Runtime Error: Variable limit reached.\n");
            return 0;
        }

        index = env->count++;
        snprintf(env->variables[index].name,
                 sizeof(env->variables[index].name), "%s", name);
    }

    env->variables[index].value = value;
    env->variables[index].initialized = 1;

    return 1;
}

int runtime_get(RuntimeEnvironment *env, const char *name, double *value) {
    int index = find_variable(env, name);

    if (index == -1 || !env->variables[index].initialized) {
        fprintf(stderr, "Runtime Error: Undefined variable '%s'.\n", name);
        return 0;
    }

    *value = env->variables[index].value;
    return 1;
}

static int is_number(const char *text) {
    if (text == NULL || *text == '\0') return 0;

    char *end;
    strtod(text, &end);

    return *end == '\0';
}

static int get_value(
    RuntimeEnvironment *env,
    const char *operand,
    double *value
) {
    if (is_number(operand)) {
        *value = strtod(operand, NULL);
        return 1;
    }

    return runtime_get(env, operand, value);
}

static int find_label(CTACProgram *program, const char *label) {
    for (int i = 0; i < program->count; i++) {
        CTACInstruction *instruction = &program->instructions[i];

        if (strcmp(instruction->op, "LABEL") == 0 &&
            strcmp(instruction->result, label) == 0) {
            return i;
        }
    }

    return -1;
}

static void execute_print(
    RuntimeEnvironment *env,
    const char *format,
    const char *operand
) {
    double value = 0;

    if (operand != NULL && operand[0] != '\0') {
        if (!get_value(env, operand, &value)) return;
    }

    const char *start = format;

    if (*start == '"') start++;

    size_t length = strlen(start);

    if (length > 0 && start[length - 1] == '"') {
        length--;
    }

    int substituted = 0;

    for (size_t i = 0; i < length; i++) {
        if (start[i] == '\\' && i + 1 < length) {
            i++;

            if (start[i] == 'n') putchar('\n');
            else if (start[i] == 't') putchar('\t');
            else putchar(start[i]);

            continue;
        }

        if (start[i] == '%' && i + 1 < length &&
            !substituted && operand != NULL && operand[0] != '\0') {

            char specifier = start[++i];

            if (specifier == 'd' || specifier == 'i') {
                printf("%d", (int)value);
            } else if (specifier == 'f') {
                printf("%g", value);
            } else if (specifier == 'c') {
                putchar((char)value);
            } else {
                putchar('%');
                putchar(specifier);
            }

            substituted = 1;
            continue;
        }

        putchar(start[i]);
    }
}

void runtime_execute(RuntimeEnvironment *env, CTACProgram *program) {
    printf("\n========== RUNTIME EXECUTION ==========\n");

    int pc = 0;
    int steps = 0;
    const int max_steps = 100000;

    while (pc < program->count && steps++ < max_steps) {
        CTACInstruction *instruction = &program->instructions[pc];

        double left = 0;
        double right = 0;
        double result = 0;

        if (strcmp(instruction->op, "LABEL") == 0) {
            pc++;
        }
        else if (strcmp(instruction->op, "GOTO") == 0) {
            int target = find_label(program, instruction->result);

            if (target < 0) {
                fprintf(stderr, "Runtime Error: Label not found.\n");
                break;
            }

            pc = target + 1;
        }
        else if (strcmp(instruction->op, "IF_FALSE") == 0) {
            if (!get_value(env, instruction->arg1, &left)) break;

            if (left == 0) {
                int target = find_label(program, instruction->result);

                if (target < 0) {
                    fprintf(stderr, "Runtime Error: Label not found.\n");
                    break;
                }

                pc = target + 1;
            } else {
                pc++;
            }
        }
        else if (strcmp(instruction->op, "=") == 0) {
            if (!get_value(env, instruction->arg1, &left)) break;

            runtime_set(env, instruction->result, left);
            pc++;
        }
        else if (strcmp(instruction->op, "INPUT") == 0) {
            printf("Enter %s: ", instruction->arg1);
            fflush(stdout);

            if (scanf("%lf", &left) != 1) {
                fprintf(stderr, "\nRuntime Error: Invalid input.\n");
                break;
            }

            runtime_set(env, instruction->arg1, left);
            pc++;
        }
        else if (strcmp(instruction->op, "PRINT") == 0) {
            execute_print(env, instruction->arg1, instruction->arg2);
            pc++;
        }
        else if (strcmp(instruction->op, "RETURN") == 0) {
            if (instruction->arg1[0] != '\0') {
                if (!get_value(env, instruction->arg1, &left)) break;
            }

            break;
        }
        else {
            if (!get_value(env, instruction->arg1, &left) ||
                !get_value(env, instruction->arg2, &right)) {
                break;
            }

            const char *op = instruction->op;

            if (strcmp(op, "+") == 0) result = left + right;
            else if (strcmp(op, "-") == 0) result = left - right;
            else if (strcmp(op, "*") == 0) result = left * right;
            else if (strcmp(op, "/") == 0) {
                if (right == 0) {
                    fprintf(stderr, "Runtime Error: Division by zero.\n");
                    break;
                }
                result = left / right;
            }
            else if (strcmp(op, "%") == 0) {
                if (right == 0) {
                    fprintf(stderr, "Runtime Error: Modulo by zero.\n");
                    break;
                }
                result = (double)((int)left % (int)right);
            }
            else if (strcmp(op, "<") == 0) result = left < right;
            else if (strcmp(op, ">") == 0) result = left > right;
            else if (strcmp(op, "<=") == 0) result = left <= right;
            else if (strcmp(op, ">=") == 0) result = left >= right;
            else if (strcmp(op, "==") == 0) result = left == right;
            else if (strcmp(op, "!=") == 0) result = left != right;
            else if (strcmp(op, "&&") == 0) result = left && right;
            else if (strcmp(op, "||") == 0) result = left || right;
            else {
                fprintf(stderr, "Runtime Error: Unknown operator '%s'.\n", op);
                break;
            }

            runtime_set(env, instruction->result, result);
            pc++;
        }
    }

    if (steps >= max_steps) {
        fprintf(stderr, "Runtime Error: Execution step limit reached.\n");
    }

    printf("\n=======================================\n");
}