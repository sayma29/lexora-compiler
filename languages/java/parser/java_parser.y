
%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../ast/java_ast.h"

JavaNode *java_root = NULL;

int yylex(void);
void yyerror(const char *message);

static char *copy_text(const char *text) {
    if (!text) return NULL;

    char *copy = malloc(strlen(text) + 1);
    if (!copy) {
        fprintf(stderr, "Java Parser: Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    strcpy(copy, text);
    return copy;
}

static JavaNode *make_node(
    JavaNodeType type,
    const char *value,
    JavaNode *left,
    JavaNode *right
) {
    return java_create_node(type, value, left, right);
}
%}

%code requires {
#include "../ast/java_ast.h"
}

%union {
    char *text;
    JavaNode *node;
}

%token <text> JAVA_IDENTIFIER JAVA_NUMBER JAVA_STRING

%token JAVA_INT JAVA_FLOAT JAVA_DOUBLE JAVA_BOOLEAN
%token JAVA_CHAR JAVA_STRING_TYPE JAVA_VOID

%token JAVA_IF JAVA_ELSE JAVA_WHILE JAVA_FOR JAVA_RETURN
%token JAVA_CLASS JAVA_PUBLIC JAVA_STATIC

%token JAVA_TRUE JAVA_FALSE JAVA_NULL

%token JAVA_SYSTEM JAVA_OUT JAVA_PRINT JAVA_PRINTLN

%token JAVA_PLUS JAVA_MINUS JAVA_MULTIPLY JAVA_DIVIDE JAVA_MODULO
%token JAVA_ASSIGN JAVA_EQUAL JAVA_NOT_EQUAL
%token JAVA_LESS JAVA_GREATER JAVA_LESS_EQUAL JAVA_GREATER_EQUAL
%token JAVA_INCREMENT JAVA_DECREMENT
%token JAVA_AND JAVA_OR JAVA_NOT

%token JAVA_LPAREN JAVA_RPAREN
%token JAVA_LBRACE JAVA_RBRACE
%token JAVA_LBRACKET JAVA_RBRACKET
%token JAVA_SEMICOLON JAVA_COMMA JAVA_DOT
%token JAVA_UNKNOWN

%type <node> program class_body main_method
%type <node> block statements statement
%type <node> declaration declaration_core
%type <node> assignment assignment_core
%type <node> if_statement while_statement for_statement
%type <node> output_statement return_statement
%type <node> expression optional_expression
%type <node> for_initializer for_update

%type <text> data_type

%left JAVA_OR
%left JAVA_AND
%left JAVA_EQUAL JAVA_NOT_EQUAL
%left JAVA_LESS JAVA_GREATER JAVA_LESS_EQUAL JAVA_GREATER_EQUAL
%left JAVA_PLUS JAVA_MINUS
%left JAVA_MULTIPLY JAVA_DIVIDE JAVA_MODULO
%right JAVA_NOT UMINUS

%%

program:
    JAVA_PUBLIC JAVA_CLASS JAVA_IDENTIFIER
    JAVA_LBRACE class_body JAVA_RBRACE
    {
        java_root = make_node(
            JAVA_NODE_PROGRAM,
            $3,
            $5,
            NULL
        );

        free($3);
    }
;

class_body:
    main_method
    {
        $$ = $1;
    }
;

main_method:
    JAVA_PUBLIC JAVA_STATIC JAVA_VOID JAVA_IDENTIFIER
    JAVA_LPAREN JAVA_STRING_TYPE JAVA_LBRACKET JAVA_RBRACKET
    JAVA_IDENTIFIER JAVA_RPAREN block
    {
        $$ = $11;
        free($4);
        free($9);
    }
;

block:
    JAVA_LBRACE statements JAVA_RBRACE
    {
        $$ = make_node(
            JAVA_NODE_BLOCK,
            "BLOCK",
            $2,
            NULL
        );
    }
;

statements:
    %empty
    {
        $$ = NULL;
    }
  | statements statement
    {
        if (!$1) {
            $$ = $2;
        } else {
            java_append_node($1, $2);
            $$ = $1;
        }
    }
;

statement:
    declaration
    {
        $$ = $1;
    }
  | assignment
    {
        $$ = $1;
    }
  | JAVA_IDENTIFIER JAVA_INCREMENT JAVA_SEMICOLON { $$ = make_node(JAVA_NODE_ASSIGNMENT, "INCREMENT", make_node(JAVA_NODE_EXPRESSION, $1, NULL, NULL), NULL); free($1); }
  | JAVA_IDENTIFIER JAVA_DECREMENT JAVA_SEMICOLON { $$ = make_node(JAVA_NODE_ASSIGNMENT, "DECREMENT", make_node(JAVA_NODE_EXPRESSION, $1, NULL, NULL), NULL); free($1); }
  | if_statement
    {
        $$ = $1;
    }
  | while_statement
    {
        $$ = $1;
    }
  | for_statement
    {
        $$ = $1;
    }
  | output_statement
    {
        $$ = $1;
    }
  | return_statement
    {
        $$ = $1;
    }
  | block
    {
        $$ = $1;
    }
;

data_type:
    JAVA_INT       { $$ = copy_text("int"); }
  | JAVA_FLOAT     { $$ = copy_text("float"); }
  | JAVA_DOUBLE    { $$ = copy_text("double"); }
  | JAVA_BOOLEAN   { $$ = copy_text("boolean"); }
  | JAVA_CHAR      { $$ = copy_text("char"); }
  | JAVA_STRING_TYPE { $$ = copy_text("String"); }
;

declaration:
    declaration_core JAVA_SEMICOLON
    {
        $$ = $1;
    }
;

declaration_core:
    data_type JAVA_IDENTIFIER
    {
        char buffer[256];

        snprintf(
            buffer,
            sizeof(buffer),
            "%s %s",
            $1,
            $2
        );

        $$ = make_node(
            JAVA_NODE_DECLARATION,
            buffer,
            NULL,
            NULL
        );

        free($1);
        free($2);
    }
  | data_type JAVA_IDENTIFIER JAVA_ASSIGN expression
    {
        char buffer[256];

        snprintf(
            buffer,
            sizeof(buffer),
            "%s %s",
            $1,
            $2
        );

        $$ = make_node(
            JAVA_NODE_DECLARATION,
            buffer,
            $4,
            NULL
        );

        free($1);
        free($2);
    }
;

assignment:
    assignment_core JAVA_SEMICOLON
    {
        $$ = $1;
    }
;

assignment_core:
    JAVA_IDENTIFIER JAVA_ASSIGN expression
    {
        $$ = make_node(
            JAVA_NODE_ASSIGNMENT,
            $1,
            $3,
            NULL
        );

        free($1);
    }
;

if_statement:
    JAVA_IF JAVA_LPAREN expression JAVA_RPAREN block
    {
        $$ = make_node(
            JAVA_NODE_IF,
            "IF",
            $3,
            $5
        );
    }
  | JAVA_IF JAVA_LPAREN expression JAVA_RPAREN block
    JAVA_ELSE block
    {
        $$ = make_node(
            JAVA_NODE_IF,
            "IF_ELSE",
            $3,
            $5
        );

        $$->third = $7;
    }
;

while_statement:
    JAVA_WHILE JAVA_LPAREN expression JAVA_RPAREN block
    {
        $$ = make_node(
            JAVA_NODE_WHILE,
            "WHILE",
            $3,
            $5
        );
    }
;

for_initializer:
    %empty
    {
        $$ = NULL;
    }
  | declaration_core
    {
        $$ = $1;
    }
  | assignment_core
    {
        $$ = $1;
    }
;

optional_expression:
    %empty
    {
        $$ = NULL;
    }
  | expression
    {
        $$ = $1;
    }
;

for_update:
    %empty
    {
        $$ = NULL;
    }
  | assignment_core
    {
        $$ = $1;
    }
  | JAVA_IDENTIFIER JAVA_INCREMENT
    {
        $$ = make_node(
            JAVA_NODE_ASSIGNMENT,
            "INCREMENT",
            make_node(JAVA_NODE_EXPRESSION, $1, NULL, NULL),
            NULL
        );

        free($1);
    }
  | JAVA_IDENTIFIER JAVA_DECREMENT
    {
        $$ = make_node(
            JAVA_NODE_ASSIGNMENT,
            "DECREMENT",
            make_node(JAVA_NODE_EXPRESSION, $1, NULL, NULL),
            NULL
        );

        free($1);
    }
;

for_statement:
    JAVA_FOR JAVA_LPAREN
    for_initializer JAVA_SEMICOLON
    optional_expression JAVA_SEMICOLON
    for_update JAVA_RPAREN block
    {
        $$ = make_node(
            JAVA_NODE_FOR,
            "FOR",
            $3,
            $5
        );

        $$->third = $9;

        if ($9) {
            $9->right = $7;
        }
    }
;

output_statement:
    JAVA_SYSTEM JAVA_DOT JAVA_OUT JAVA_DOT
    JAVA_PRINTLN JAVA_LPAREN expression JAVA_RPAREN
    JAVA_SEMICOLON
    {
        $$ = make_node(
            JAVA_NODE_OUTPUT,
            "PRINTLN",
            $7,
            NULL
        );
    }
  | JAVA_SYSTEM JAVA_DOT JAVA_OUT JAVA_DOT
    JAVA_PRINT JAVA_LPAREN expression JAVA_RPAREN
    JAVA_SEMICOLON
    {
        $$ = make_node(
            JAVA_NODE_OUTPUT,
            "PRINT",
            $7,
            NULL
        );
    }
;

return_statement:
    JAVA_RETURN optional_expression JAVA_SEMICOLON
    {
        $$ = make_node(
            JAVA_NODE_RETURN,
            "RETURN",
            $2,
            NULL
        );
    }
;

expression:
    JAVA_NUMBER
    {
        $$ = make_node(
            JAVA_NODE_EXPRESSION,
            $1,
            NULL,
            NULL
        );

        free($1);
    }
  | JAVA_STRING
    {
        $$ = make_node(
            JAVA_NODE_EXPRESSION,
            $1,
            NULL,
            NULL
        );

        free($1);
    }
  | JAVA_IDENTIFIER
    {
        $$ = make_node(
            JAVA_NODE_EXPRESSION,
            $1,
            NULL,
            NULL
        );

        free($1);
    }
  | JAVA_TRUE
    {
        $$ = make_node(JAVA_NODE_EXPRESSION, "true", NULL, NULL);
    }
  | JAVA_FALSE
    {
        $$ = make_node(JAVA_NODE_EXPRESSION, "false", NULL, NULL);
    }
  | JAVA_NULL
    {
        $$ = make_node(JAVA_NODE_EXPRESSION, "null", NULL, NULL);
    }
  | expression JAVA_PLUS expression
    {
        $$ = make_node(JAVA_NODE_EXPRESSION, "+", $1, $3);
    }
  | expression JAVA_MINUS expression
    {
        $$ = make_node(JAVA_NODE_EXPRESSION, "-", $1, $3);
    }
  | expression JAVA_MULTIPLY expression
    {
        $$ = make_node(JAVA_NODE_EXPRESSION, "*", $1, $3);
    }
  | expression JAVA_DIVIDE expression
    {
        $$ = make_node(JAVA_NODE_EXPRESSION, "/", $1, $3);
    }
  | expression JAVA_MODULO expression
    {
        $$ = make_node(JAVA_NODE_EXPRESSION, "%", $1, $3);
    }
  | expression JAVA_LESS expression
    {
        $$ = make_node(JAVA_NODE_EXPRESSION, "<", $1, $3);
    }
  | expression JAVA_GREATER expression
    {
        $$ = make_node(JAVA_NODE_EXPRESSION, ">", $1, $3);
    }
  | expression JAVA_LESS_EQUAL expression
    {
        $$ = make_node(JAVA_NODE_EXPRESSION, "<=", $1, $3);
    }
  | expression JAVA_GREATER_EQUAL expression
    {
        $$ = make_node(JAVA_NODE_EXPRESSION, ">=", $1, $3);
    }
  | expression JAVA_EQUAL expression
    {
        $$ = make_node(JAVA_NODE_EXPRESSION, "==", $1, $3);
    }
  | expression JAVA_NOT_EQUAL expression
    {
        $$ = make_node(JAVA_NODE_EXPRESSION, "!=", $1, $3);
    }
  | expression JAVA_AND expression
    {
        $$ = make_node(JAVA_NODE_EXPRESSION, "&&", $1, $3);
    }
  | expression JAVA_OR expression
    {
        $$ = make_node(JAVA_NODE_EXPRESSION, "||", $1, $3);
    }
  | JAVA_NOT expression
    {
        $$ = make_node(JAVA_NODE_EXPRESSION, "!", $2, NULL);
    }
  | JAVA_MINUS expression %prec UMINUS
    {
        $$ = make_node(JAVA_NODE_EXPRESSION, "UMINUS", $2, NULL);
    }
  | JAVA_LPAREN expression JAVA_RPAREN
    {
        $$ = $2;
    }
;

%%

void yyerror(const char *message) {
    fprintf(stderr, "Java Parser Error: %s\n", message);
}

int java_parse(void) {
    return yyparse();
}
