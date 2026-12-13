#ifndef JAVA_PARSER_H
#define JAVA_PARSER_H

#include "../ast/java_ast.h"

extern JavaNode *java_root;

int java_parse(void);

#endif