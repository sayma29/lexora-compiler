%code requires {
    #include "cpp_parser.h"
}

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cpp_parser.h"

int yylex(void);
void yyerror(const char *s);

CPPNode *cpp_root = NULL;

static CPPNode *make_node(CPPNodeType type, const char *value,
                          CPPNode *left, CPPNode *right) {
    CPPNode *node = (CPPNode *)calloc(1, sizeof(CPPNode));

    if (!node) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }

    node->type = type;

    if (value)
        strncpy(node->value, value, sizeof(node->value) - 1);

    node->left = left;
    node->right = right;

    return node;
}

static void append_node(CPPNode *parent, CPPNode *child) {
    if (!parent || !child) return;

    CPPNode *current = parent;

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
%token COUT CIN ENDL
%token TRUE FALSE

%token ASSIGN
%token PLUS MINUS MULTIPLY DIVIDE MODULO
%token INCREMENT DECREMENT

%token EQ NE GT LT GE LE
%token AND OR NOT

%token INSERTION EXTRACTION

%token SEMICOLON COMMA
%token LPAREN RPAREN LBRACE RBRACE
%token INVALID

%type <node> program function block statement_list statement
%type <node> declaration assignment if_statement
%type <node> while_statement for_statement for_init
%type <node> for_update optional_expression
%type <node> output_statement output_items output_item
%type <node> input_statement return_statement
%type <node> expression

%nonassoc LOWER_THAN_ELSE
%nonassoc ELSE

%left OR
%left AND
%left EQ NE
%left GT LT GE LE
%left PLUS MINUS
%left MULTIPLY DIVIDE MODULO
%right NOT
%right UMINUS

%start program

%%

program:
    function
    {
        cpp_root = make_node(CPP_NODE_PROGRAM, "PROGRAM", $1, NULL);
        $$ = cpp_root;
    }
    ;

function:
    INT IDENTIFIER LPAREN RPAREN block
    {
        $$ = make_node(CPP_NODE_BLOCK, $2, $5, NULL);
        free($2);
    }
    | VOID IDENTIFIER LPAREN RPAREN block
    {
        $$ = make_node(CPP_NODE_BLOCK, $2, $5, NULL);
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
    statement_list statement
    {
        if (!$1)
            $$ = $2;
        else {
            $$ = $1;
            append_node($$, $2);
        }
    }
    | %empty
    {
        $$ = NULL;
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
        CPPNode *id = make_node(CPP_NODE_EXPRESSION, $2, NULL, NULL);
        $$ = make_node(CPP_NODE_DECLARATION, "int", NULL, id);
        free($2);
    }
    | INT IDENTIFIER ASSIGN expression SEMICOLON
    {
        CPPNode *id = make_node(CPP_NODE_EXPRESSION, $2, NULL, NULL);
        $$ = make_node(CPP_NODE_DECLARATION, "int", $4, id);
        free($2);
    }
    | FLOAT IDENTIFIER SEMICOLON
    {
        CPPNode *id = make_node(CPP_NODE_EXPRESSION, $2, NULL, NULL);
        $$ = make_node(CPP_NODE_DECLARATION, "float", NULL, id);
        free($2);
    }
    | FLOAT IDENTIFIER ASSIGN expression SEMICOLON
    {
        CPPNode *id = make_node(CPP_NODE_EXPRESSION, $2, NULL, NULL);
        $$ = make_node(CPP_NODE_DECLARATION, "float", $4, id);
        free($2);
    }
    | DOUBLE IDENTIFIER SEMICOLON
    {
        CPPNode *id = make_node(CPP_NODE_EXPRESSION, $2, NULL, NULL);
        $$ = make_node(CPP_NODE_DECLARATION, "double", NULL, id);
        free($2);
    }
    | DOUBLE IDENTIFIER ASSIGN expression SEMICOLON
    {
        CPPNode *id = make_node(CPP_NODE_EXPRESSION, $2, NULL, NULL);
        $$ = make_node(CPP_NODE_DECLARATION, "double", $4, id);
        free($2);
    }
    | CHAR IDENTIFIER SEMICOLON
    {
        CPPNode *id = make_node(CPP_NODE_EXPRESSION, $2, NULL, NULL);
        $$ = make_node(CPP_NODE_DECLARATION, "char", NULL, id);
        free($2);
    }
    | CHAR IDENTIFIER ASSIGN expression SEMICOLON
    {
        CPPNode *id = make_node(CPP_NODE_EXPRESSION, $2, NULL, NULL);
        $$ = make_node(CPP_NODE_DECLARATION, "char", $4, id);
        free($2);
    }
    | BOOL IDENTIFIER SEMICOLON
    {
        CPPNode *id = make_node(CPP_NODE_EXPRESSION, $2, NULL, NULL);
        $$ = make_node(CPP_NODE_DECLARATION, "bool", NULL, id);
        free($2);
    }
    | BOOL IDENTIFIER ASSIGN expression SEMICOLON
    {
        CPPNode *id = make_node(CPP_NODE_EXPRESSION, $2, NULL, NULL);
        $$ = make_node(CPP_NODE_DECLARATION, "bool", $4, id);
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
    IF LPAREN expression RPAREN block %prec LOWER_THAN_ELSE
    {
        $$ = make_node(CPP_NODE_IF, "IF", $3, $5);
    }
    | IF LPAREN expression RPAREN block ELSE block
    {
        CPPNode *node = make_node(CPP_NODE_IF, "IF", $3, $5);
        $5->next = $7;
        $$ = node;
    }
    ;

while_statement:
    WHILE LPAREN expression RPAREN block
    {
        $$ = make_node(CPP_NODE_WHILE_LOOP, "WHILE", $3, $5);
    }
    ;

for_statement:
    FOR LPAREN for_init SEMICOLON optional_expression SEMICOLON for_update RPAREN block
    {
        CPPNode *node = make_node(CPP_NODE_FOR_LOOP, "FOR", $3, $5);

        if ($5) {
            $5->next = $7;

            if ($7)
                $7->next = $9;
            else
                $5->next = $9;

        } else if ($3) {
            $3->next = $7;

            if ($7)
                $7->next = $9;
            else
                $3->next = $9;

        } else {
            node->right = $7 ? $7 : $9;

            if ($7)
                $7->next = $9;
        }

        $$ = node;
    }
    ;

for_init:
    INT IDENTIFIER ASSIGN expression
    {
        CPPNode *id = make_node(CPP_NODE_EXPRESSION, $2, NULL, NULL);
        $$ = make_node(CPP_NODE_DECLARATION, "int", $4, id);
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

for_update:
    IDENTIFIER INCREMENT
    {
        CPPNode *id = make_node(CPP_NODE_EXPRESSION, $1, NULL, NULL);
        $$ = make_node(CPP_NODE_EXPRESSION, "++", id, NULL);
        free($1);
    }
    | IDENTIFIER DECREMENT
    {
        CPPNode *id = make_node(CPP_NODE_EXPRESSION, $1, NULL, NULL);
        $$ = make_node(CPP_NODE_EXPRESSION, "--", id, NULL);
        free($1);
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
    expression
    {
        $$ = $1;
    }
    | %empty
    {
        $$ = NULL;
    }
    ;

/* Chained cout output support */

output_statement:
    COUT INSERTION output_items SEMICOLON
    {
        $$ = $3;
    }
    ;

output_items:
    output_item
    {
        $$ = $1;
    }
    | output_items INSERTION output_item
    {
        $$ = $1;
        append_node($$, $3);
    }
    ;

output_item:
    STRING_LITERAL
    {
        $$ = make_node(CPP_NODE_OUTPUT, $1, NULL, NULL);
        free($1);
    }
    | expression
    {
        $$ = make_node(CPP_NODE_OUTPUT, "COUT", $1, NULL);
    }
    | ENDL
    {
        $$ = make_node(CPP_NODE_OUTPUT, "ENDL", NULL, NULL);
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
    | CHAR_LITERAL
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
    | NOT expression
    {
        $$ = make_node(CPP_NODE_EXPRESSION, "!", $2, NULL);
    }
    | MINUS expression %prec UMINUS
    {
        $$ = make_node(CPP_NODE_EXPRESSION, "NEG", $2, NULL);
    }
    | IDENTIFIER INCREMENT
    {
        CPPNode *id = make_node(CPP_NODE_EXPRESSION, $1, NULL, NULL);
        $$ = make_node(CPP_NODE_EXPRESSION, "++", id, NULL);
        free($1);
    }
    | IDENTIFIER DECREMENT
    {
        CPPNode *id = make_node(CPP_NODE_EXPRESSION, $1, NULL, NULL);
        $$ = make_node(CPP_NODE_EXPRESSION, "--", id, NULL);
        free($1);
    }
    ;

%%

void yyerror(const char *s) {
    fprintf(stderr, "C++ Parser Error: %s\n", s);
}