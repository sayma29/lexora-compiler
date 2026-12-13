#include <stdio.h>
#include <stdlib.h>

#include "../parser/java_parser.tab.h"

extern FILE *yyin;
extern int yylex(void);
extern char *yytext;
extern int yylineno;

const char *token_name(int token) {
    switch (token) {
        case JAVA_IDENTIFIER: return "IDENTIFIER";
        case JAVA_NUMBER: return "NUMBER";
        case JAVA_STRING: return "STRING";

        case JAVA_INT: return "INT";
        case JAVA_FLOAT: return "FLOAT";
        case JAVA_DOUBLE: return "DOUBLE";
        case JAVA_BOOLEAN: return "BOOLEAN";
        case JAVA_CHAR: return "CHAR";
        case JAVA_STRING_TYPE: return "STRING_TYPE";
        case JAVA_VOID: return "VOID";

        case JAVA_IF: return "IF";
        case JAVA_ELSE: return "ELSE";
        case JAVA_WHILE: return "WHILE";
        case JAVA_FOR: return "FOR";
        case JAVA_RETURN: return "RETURN";

        case JAVA_CLASS: return "CLASS";
        case JAVA_PUBLIC: return "PUBLIC";
        case JAVA_STATIC: return "STATIC";

        case JAVA_SYSTEM: return "SYSTEM";
        case JAVA_OUT: return "OUT";
        case JAVA_PRINT: return "PRINT";
        case JAVA_PRINTLN: return "PRINTLN";

        case JAVA_PLUS: return "PLUS";
        case JAVA_MINUS: return "MINUS";
        case JAVA_MULTIPLY: return "MULTIPLY";
        case JAVA_DIVIDE: return "DIVIDE";
        case JAVA_ASSIGN: return "ASSIGN";

        case JAVA_EQUAL: return "EQUAL";
        case JAVA_NOT_EQUAL: return "NOT_EQUAL";
        case JAVA_LESS: return "LESS";
        case JAVA_GREATER: return "GREATER";

        case JAVA_INCREMENT: return "INCREMENT";
        case JAVA_DECREMENT: return "DECREMENT";

        case JAVA_LPAREN: return "LPAREN";
        case JAVA_RPAREN: return "RPAREN";
        case JAVA_LBRACE: return "LBRACE";
        case JAVA_RBRACE: return "RBRACE";
        case JAVA_SEMICOLON: return "SEMICOLON";
        case JAVA_DOT: return "DOT";

        case JAVA_UNKNOWN: return "UNKNOWN";
        default: return "OTHER";
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: java_lexer.exe <source_file.java>\n");
        return 1;
    }

    yyin = fopen(argv[1], "r");

    if (!yyin) {
        perror("Unable to open Java source file");
        return 1;
    }

    printf("================================\n");
    printf("       LEXORA JAVA LEXER\n");
    printf("================================\n\n");

    printf("%-20s %-20s %s\n", "TOKEN", "LEXEME", "LINE");
    printf("------------------------------------------------\n");

    int token;

    while ((token = yylex()) != 0) {
        printf(
            "%-20s %-20s %d\n",
            token_name(token),
            yytext,
            yylineno
        );

        if (token == JAVA_UNKNOWN) {
            fclose(yyin);
            return 1;
        }
    }

    printf("------------------------------------------------\n");
    printf("Java Lexical Analysis: SUCCESS\n");

    fclose(yyin);
    return 0;
}