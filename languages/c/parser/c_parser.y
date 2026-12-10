
%code requires {
    #include "c_parser.h"
}

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "c_parser.h"

int yylex(void);
void yyerror(const char *message);

CNode *root = NULL;

static CNode *create_node(
    CNodeType type,
    const char *value,
    CNode *left,
    CNode *right
) {
    CNode *node = calloc(1, sizeof(CNode));

    if (!node) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    node->type = type;
    snprintf(node->value, sizeof(node->value),
             "%s", value ? value : "");

    node->left = left;
    node->right = right;

    return node;
}

static CNode *append_node(CNode *list, CNode *node) {
    if (!list) return node;

    CNode *current = list;

    while (current->next) {
        current = current->next;
    }

    current->next = node;
    return list;
}
%}

%union {
    char *text;
    CNode *node;
}

%token <text> IDENTIFIER NUMBER STRING_LITERAL

%token INT FLOAT DOUBLE CHAR VOID MAIN
%token IF ELSE FOR WHILE RETURN
%token PRINTF SCANF

%token LE GE EQ NE AND OR INC DEC

%type <node> program function_definition
%type <node> statement statement_list
%type <node> declaration assignment
%type <node> expression condition
%type <node> for_init block input_statement
%type <text> data_type

%left OR
%left AND
%left EQ NE
%left '<' '>' LE GE
%left '+' '-'
%left '*' '/' '%'
%precedence LOWER_THAN_ELSE
%precedence ELSE

%%

program:
      function_definition
      {
          root = create_node(C_NODE_PROGRAM, "PROGRAM", $1, NULL);
          $$ = root;
      }
    | statement_list
      {
          root = create_node(C_NODE_PROGRAM, "PROGRAM", $1, NULL);
          $$ = root;
      }
    ;

function_definition:
      INT MAIN '(' ')' block
      {
          $$ = create_node(C_NODE_BLOCK, "main", $5, NULL);
      }
    | VOID MAIN '(' ')' block
      {
          $$ = create_node(C_NODE_BLOCK, "main", $5, NULL);
      }
    ;

statement_list:
      statement
      {
          $$ = $1;
      }
    | statement_list statement
      {
          $$ = append_node($1, $2);
      }
    ;

statement:
      declaration ';'
      {
          $$ = $1;
      }
    | assignment ';'
      {
          $$ = $1;
      }
    | IF '(' condition ')' statement %prec LOWER_THAN_ELSE
      {
          $$ = create_node(C_NODE_IF, "IF", $3, $5);
      }
    | IF '(' condition ')' statement ELSE statement
      {
          CNode *branches =
              create_node(C_NODE_BLOCK, "THEN", $5, $7);

          $$ = create_node(C_NODE_IF, "IF", $3, branches);
      }
    | WHILE '(' condition ')' statement
      {
          $$ = create_node(C_NODE_WHILE_LOOP, "WHILE", $3, $5);
      }
    | FOR '(' for_init ';' condition ';' assignment ')' statement
      {
          CNode *parts =
              create_node(C_NODE_BLOCK, "FOR_PARTS", $3, $5);

          parts->next = $7;

          $$ = create_node(C_NODE_FOR_LOOP, "FOR", parts, $9);
      }
    | block
      {
          $$ = $1;
      }
    | RETURN expression ';'
      {
          $$ = create_node(C_NODE_RETURN, "RETURN", $2, NULL);
      }
    | RETURN ';'
      {
          $$ = create_node(C_NODE_RETURN, "RETURN", NULL, NULL);
      }
    | PRINTF '(' STRING_LITERAL ')' ';'
      {
          $$ = create_node(C_NODE_PRINT, $3, NULL, NULL);
      }
    | PRINTF '(' STRING_LITERAL ',' expression ')' ';'
      {
          $$ = create_node(C_NODE_PRINT, $3, $5, NULL);
      }
    | input_statement
      {
          $$ = $1;
      }
    ;

input_statement:
      SCANF '(' STRING_LITERAL ',' '&' IDENTIFIER ')' ';'
      {
          $$ = create_node(C_NODE_INPUT, $6, NULL, NULL);
      }
    ;

block:
      '{' statement_list '}'
      {
          $$ = create_node(C_NODE_BLOCK, "BLOCK", $2, NULL);
      }
    | '{' '}'
      {
          $$ = create_node(C_NODE_BLOCK, "BLOCK", NULL, NULL);
      }
    ;

data_type:
      INT    { $$ = "int"; }
    | FLOAT  { $$ = "float"; }
    | DOUBLE { $$ = "double"; }
    | CHAR   { $$ = "char"; }
    ;

declaration:
      data_type IDENTIFIER
      {
          char name[256];
          snprintf(name, sizeof(name), "%s %s", $1, $2);

          $$ = create_node(C_NODE_DECLARATION, name, NULL, NULL);
      }
    | data_type IDENTIFIER '=' expression
      {
          char name[256];
          snprintf(name, sizeof(name), "%s %s", $1, $2);

          $$ = create_node(C_NODE_DECLARATION, name, $4, NULL);
      }
    ;

for_init:
      declaration { $$ = $1; }
    | assignment  { $$ = $1; }
    | %empty      { $$ = NULL; }
    ;

assignment:
      IDENTIFIER '=' expression
      {
          $$ = create_node(C_NODE_ASSIGNMENT, $1, $3, NULL);
      }
    | IDENTIFIER INC
      {
          CNode *var =
              create_node(C_NODE_EXPRESSION, $1, NULL, NULL);

          $$ = create_node(C_NODE_ASSIGNMENT, "++", var, NULL);
      }
    | IDENTIFIER DEC
      {
          CNode *var =
              create_node(C_NODE_EXPRESSION, $1, NULL, NULL);

          $$ = create_node(C_NODE_ASSIGNMENT, "--", var, NULL);
      }
    ;

condition:
      expression { $$ = $1; }
    ;

expression:
      NUMBER
      {
          $$ = create_node(C_NODE_EXPRESSION, $1, NULL, NULL);
      }
    | IDENTIFIER
      {
          $$ = create_node(C_NODE_EXPRESSION, $1, NULL, NULL);
      }
    | expression '+' expression
      {
          $$ = create_node(C_NODE_EXPRESSION, "+", $1, $3);
      }
    | expression '-' expression
      {
          $$ = create_node(C_NODE_EXPRESSION, "-", $1, $3);
      }
    | expression '*' expression
      {
          $$ = create_node(C_NODE_EXPRESSION, "*", $1, $3);
      }
    | expression '/' expression
      {
          $$ = create_node(C_NODE_EXPRESSION, "/", $1, $3);
      }
    | expression '%' expression
      {
          $$ = create_node(C_NODE_EXPRESSION, "%", $1, $3);
      }
    | expression '<' expression
      {
          $$ = create_node(C_NODE_EXPRESSION, "<", $1, $3);
      }
    | expression '>' expression
      {
          $$ = create_node(C_NODE_EXPRESSION, ">", $1, $3);
      }
    | expression LE expression
      {
          $$ = create_node(C_NODE_EXPRESSION, "<=", $1, $3);
      }
    | expression GE expression
      {
          $$ = create_node(C_NODE_EXPRESSION, ">=", $1, $3);
      }
    | expression EQ expression
      {
          $$ = create_node(C_NODE_EXPRESSION, "==", $1, $3);
      }
    | expression NE expression
      {
          $$ = create_node(C_NODE_EXPRESSION, "!=", $1, $3);
      }
    | expression AND expression
      {
          $$ = create_node(C_NODE_EXPRESSION, "&&", $1, $3);
      }
    | expression OR expression
      {
          $$ = create_node(C_NODE_EXPRESSION, "||", $1, $3);
      }
    | '(' expression ')'
      {
          $$ = $2;
      }
    | '-' expression
      {
          $$ = create_node(C_NODE_EXPRESSION, "NEG", $2, NULL);
      }
    ;

%%

void yyerror(const char *message) {
    fprintf(stderr, "Syntax Error: %s\n", message);
}
