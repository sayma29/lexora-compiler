
%code requires {
#include "cpp_parser.h"
}

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cpp_parser.h"

int yylex(void);
void yyerror(const char *message);

CPPNode *cpp_root = NULL;

static CPPNode *make_node(CPPNodeType type, const char *value,
                          CPPNode *left, CPPNode *right) {
    CPPNode *node = (CPPNode *)calloc(1, sizeof(CPPNode));

    if (!node) {
        perror("Memory allocation failed");
        exit(EXIT_FAILURE);
    }

    node->type = type;

    if (value)
        snprintf(node->value, sizeof(node->value), "%s", value);

    node->left = left;
    node->right = right;

    return node;
}

static void append_node(CPPNode *parent, CPPNode *child) {
    if (!parent || !child) return;

    if (!parent->left) {
        parent->left = child;
        return;
    }

    CPPNode *current = parent->left;

    while (current->next)
        current = current->next;

    current->next = child;
}
%}

%union {
    char *str;
    CPPNode *node;
}

%token <str> IDENTIFIER NUMBER STRING_LITERAL CHAR_LITERAL

%token INT FLOAT DOUBLE CHAR BOOL VOID
%token IF ELSE WHILE FOR RETURN
%token COUT CIN ENDL TRUE FALSE

%token PLUS MINUS MULTIPLY DIVIDE MODULO ASSIGN
%token EQ NE GT LT GE LE AND OR NOT
%token INCREMENT DECREMENT
%token INSERTION EXTRACTION

%token SEMICOLON COMMA LPAREN RPAREN LBRACE RBRACE
%token INVALID

%type <node> program statement_list statement
%type <node> declaration assignment block
%type <node> expression condition
%type <node> if_statement while_statement for_statement
%type <node> output_statement input_statement
%type <node> return_statement for_init optional_expression

%left OR
%left AND
%left EQ NE
%left GT LT GE LE
%left PLUS MINUS
%left MULTIPLY DIVIDE MODULO
%right NOT UMINUS

%nonassoc LOWER_THAN_ELSE
%nonassoc ELSE

%start program

%%

program:
    INT IDENTIFIER LPAREN RPAREN block
    {
        CPPNode *function = make_node(CPP_NODE_BLOCK, $2, $5, NULL);
        cpp_root = make_node(CPP_NODE_PROGRAM, "PROGRAM", function, NULL);
        free($2);
    }
    ;

block:
    LBRACE statement_list RBRACE
    {
        $$ = make_node(CPP_NODE_BLOCK, "BLOCK", $2, NULL);
    }
    ;

statement_list:
    %empty
    {
        $$ = NULL;
    }
    | statement_list statement
    {
        $$ = $1;

        if (!$$)
            $$ = $2;
        else
            append_node($$, $2);
    }
    ;

statement:
    declaration        { $$ = $1; }
    | assignment       { $$ = $1; }
    | if_statement     { $$ = $1; }
    | while_statement  { $$ = $1; }
    | for_statement    { $$ = $1; }
    | output_statement { $$ = $1; }
    | input_statement  { $$ = $1; }
    | return_statement { $$ = $1; }
    | block            { $$ = $1; }
    ;

declaration:
    INT IDENTIFIER SEMICOLON
    {
        $$ = make_node(CPP_NODE_DECLARATION, "int", NULL, NULL);
        append_node($$, make_node(CPP_NODE_EXPRESSION, $2, NULL, NULL));
        free($2);
    }
    | INT IDENTIFIER ASSIGN expression SEMICOLON
    {
        $$ = make_node(CPP_NODE_DECLARATION, "int", $4, NULL);
        append_node($$, make_node(CPP_NODE_EXPRESSION, $2, NULL, NULL));
        free($2);
    }
    | FLOAT IDENTIFIER SEMICOLON
    {
        $$ = make_node(CPP_NODE_DECLARATION, "float", NULL, NULL);
        append_node($$, make_node(CPP_NODE_EXPRESSION, $2, NULL, NULL));
        free($2);
    }
    | DOUBLE IDENTIFIER SEMICOLON
    {
        $$ = make_node(CPP_NODE_DECLARATION, "double", NULL, NULL);
        append_node($$, make_node(CPP_NODE_EXPRESSION, $2, NULL, NULL));
        free($2);
    }
    | CHAR IDENTIFIER SEMICOLON
    {
        $$ = make_node(CPP_NODE_DECLARATION, "char", NULL, NULL);
        append_node($$, make_node(CPP_NODE_EXPRESSION, $2, NULL, NULL));
        free($2);
    }
    | BOOL IDENTIFIER SEMICOLON
    {
        $$ = make_node(CPP_NODE_DECLARATION, "bool", NULL, NULL);
        append_node($$, make_node(CPP_NODE_EXPRESSION, $2, NULL, NULL));
        free($2);
    }
    ;

assignment:
    IDENTIFIER ASSIGN expression SEMICOLON
    {
        $$ = make_node(CPP_NODE_ASSIGNMENT, $1, $3, NULL);
        free($1);
    }
    | IDENTIFIER INCREMENT SEMICOLON
    {
        CPPNode *expr = make_node(CPP_NODE_EXPRESSION, "++", NULL, NULL);
        $$ = make_node(CPP_NODE_ASSIGNMENT, $1, expr, NULL);
        free($1);
    }
    | IDENTIFIER DECREMENT SEMICOLON
    {
        CPPNode *expr = make_node(CPP_NODE_EXPRESSION, "--", NULL, NULL);
        $$ = make_node(CPP_NODE_ASSIGNMENT, $1, expr, NULL);
        free($1);
    }
    ;

if_statement:
    IF LPAREN condition RPAREN statement %prec LOWER_THAN_ELSE
    {
        $$ = make_node(CPP_NODE_IF, "IF", $3, $5);
    }
    | IF LPAREN condition RPAREN statement ELSE statement
    {
        $$ = make_node(CPP_NODE_IF, "IF_ELSE", $3, $5);
        $$->next = $7;
    }
    ;

while_statement:
    WHILE LPAREN condition RPAREN statement
    {
        $$ = make_node(CPP_NODE_WHILE_LOOP, "WHILE", $3, $5);
    }
    ;

for_statement:
    FOR LPAREN for_init SEMICOLON optional_expression SEMICOLON optional_expression RPAREN statement
    {
        $$ = make_node(CPP_NODE_FOR_LOOP, "FOR", $3, $5);

        if ($3) $3->next = $7;
        if ($7) $7->next = $9;
    }
    ;

for_init:
    INT IDENTIFIER ASSIGN expression
    {
        $$ = make_node(CPP_NODE_DECLARATION, "int", $4, NULL);
        append_node($$, make_node(CPP_NODE_EXPRESSION, $2, NULL, NULL));
        free($2);
    }
    | IDENTIFIER ASSIGN expression
    {
        $$ = make_node(CPP_NODE_ASSIGNMENT, $1, $3, NULL);
        free($1);
    }
    | %empty
    {
        $$ = NULL;
    }
    ;

optional_expression:
    expression { $$ = $1; }
    | %empty { $$ = NULL; }
    ;

output_statement:
    COUT INSERTION STRING_LITERAL SEMICOLON
    {
        $$ = make_node(CPP_NODE_OUTPUT, $3, NULL, NULL);
        free($3);
    }
    | COUT INSERTION expression SEMICOLON
    {
        $$ = make_node(CPP_NODE_OUTPUT, "COUT", $3, NULL);
    }
    | COUT INSERTION ENDL SEMICOLON
    {
        $$ = make_node(CPP_NODE_OUTPUT, "NEWLINE", NULL, NULL);
    }
    ;

input_statement:
    CIN EXTRACTION IDENTIFIER SEMICOLON
    {
        $$ = make_node(CPP_NODE_INPUT, $3, NULL, NULL);
        free($3);
    }
    ;

return_statement:
    RETURN expression SEMICOLON
    {
        $$ = make_node(CPP_NODE_RETURN, "RETURN", $2, NULL);
    }
    | RETURN SEMICOLON
    {
        $$ = make_node(CPP_NODE_RETURN, "RETURN", NULL, NULL);
    }
    ;

condition:
    expression { $$ = $1; }
    ;

expression:
    NUMBER
    {
        $$ = make_node(CPP_NODE_EXPRESSION, $1, NULL, NULL);
        free($1);
    }
    | IDENTIFIER
    {
        $$ = make_node(CPP_NODE_EXPRESSION, $1, NULL, NULL);
        free($1);
    }
    | TRUE
    {
        $$ = make_node(CPP_NODE_EXPRESSION, "true", NULL, NULL);
    }
    | FALSE
    {
        $$ = make_node(CPP_NODE_EXPRESSION, "false", NULL, NULL);
    }
    | LPAREN expression RPAREN
    {
        $$ = $2;
    }
    | MINUS expression %prec UMINUS
    {
        $$ = make_node(CPP_NODE_EXPRESSION, "NEG", $2, NULL);
    }
    | NOT expression
    {
        $$ = make_node(CPP_NODE_EXPRESSION, "!", $2, NULL);
    }
    | IDENTIFIER INCREMENT
    {
        CPPNode *operand = make_node(CPP_NODE_EXPRESSION, $1, NULL, NULL);
        $$ = make_node(CPP_NODE_EXPRESSION, "++", operand, NULL);
        free($1);
    }
    | IDENTIFIER DECREMENT
    {
        CPPNode *operand = make_node(CPP_NODE_EXPRESSION, $1, NULL, NULL);
        $$ = make_node(CPP_NODE_EXPRESSION, "--", operand, NULL);
        free($1);
    }
    | expression PLUS expression
    {
        $$ = make_node(CPP_NODE_EXPRESSION, "+", $1, $3);
    }
    | expression MINUS expression
    {
        $$ = make_node(CPP_NODE_EXPRESSION, "-", $1, $3);
    }
    | expression MULTIPLY expression
    {
        $$ = make_node(CPP_NODE_EXPRESSION, "*", $1, $3);
    }
    | expression DIVIDE expression
    {
        $$ = make_node(CPP_NODE_EXPRESSION, "/", $1, $3);
    }
    | expression MODULO expression
    {
        $$ = make_node(CPP_NODE_EXPRESSION, "%", $1, $3);
    }
    | expression EQ expression
    {
        $$ = make_node(CPP_NODE_EXPRESSION, "==", $1, $3);
    }
    | expression NE expression
    {
        $$ = make_node(CPP_NODE_EXPRESSION, "!=", $1, $3);
    }
    | expression GT expression
    {
        $$ = make_node(CPP_NODE_EXPRESSION, ">", $1, $3);
    }
    | expression LT expression
    {
        $$ = make_node(CPP_NODE_EXPRESSION, "<", $1, $3);
    }
    | expression GE expression
    {
        $$ = make_node(CPP_NODE_EXPRESSION, ">=", $1, $3);
    }
    | expression LE expression
    {
        $$ = make_node(CPP_NODE_EXPRESSION, "<=", $1, $3);
    }
    | expression AND expression
    {
        $$ = make_node(CPP_NODE_EXPRESSION, "&&", $1, $3);
    }
    | expression OR expression
    {
        $$ = make_node(CPP_NODE_EXPRESSION, "||", $1, $3);
    }
    ;

%%

void yyerror(const char *message) {
    fprintf(stderr, "C++ Parser error: %s\n", message);
}
