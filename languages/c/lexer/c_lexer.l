%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../parser/c_parser.tab.h"

int c_line = 1;
%}

%option noyywrap

DIGIT [0-9]
LETTER [a-zA-Z_]
ID {LETTER}({LETTER}|{DIGIT})*

%%

"int"       { return INT; }
"float"     { return FLOAT; }
"double"    { return DOUBLE; }
"char"      { return CHAR; }
"void"      { return VOID; }
"main"      { return MAIN; }

"if"        { return IF; }
"else"      { return ELSE; }
"for"       { return FOR; }
"while"     { return WHILE; }
"return"    { return RETURN; }

"printf"    { return PRINTF; }
"scanf"     { return SCANF; }

"<="        { return LE; }
">="        { return GE; }
"=="        { return EQ; }
"!="        { return NE; }
"&&"        { return AND; }
"||"        { return OR; }
"++"        { return INC; }
"--"        { return DEC; }

{DIGIT}+"."{DIGIT}+ {
    yylval.text = strdup(yytext);
    return NUMBER;
}

{DIGIT}+ {
    yylval.text = strdup(yytext);
    return NUMBER;
}

\"[^\"\n]*\" {
    yylval.text = strdup(yytext);
    return STRING_LITERAL;
}

{ID} {
    yylval.text = strdup(yytext);
    return IDENTIFIER;
}

"//".*       { }
[ \t\r]+     { }
\n           { c_line++; }

[+\-*/%=<>!;(),{}&] {
    return yytext[0];
}

. {
    fprintf(stderr, "Unknown character at line %d: %s\n",
            c_line, yytext);
}

%%