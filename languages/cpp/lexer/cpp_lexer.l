
%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../parser/cpp_parser.tab.hpp"
%}

%option noyywrap yylineno

DIGIT       [0-9]
LETTER      [a-zA-Z_]
IDENTIFIER  {LETTER}({LETTER}|{DIGIT})*
NUMBER      {DIGIT}+(\.{DIGIT}+)?
STRING      \"([^\"\\]|\\.)*\"
CHARACTER   \'([^\'\\]|\\.)\'

%%

^[ \t]*#[ \t]*include[ \t]*[<"][^>"]+[>"][ \t]* {
    /* Ignore include directives during syntax analysis.
       Original source is retained for native compilation. */
}

"using"[ \t]+"namespace"[ \t]+"std"[ \t]*";" {
    /* Accept standard namespace declaration. */
}

"int"           { return INT; }
"float"         { return FLOAT; }
"double"        { return DOUBLE; }
"char"          { return CHAR; }
"bool"          { return BOOL; }
"void"          { return VOID; }

"if"            { return IF; }
"else"          { return ELSE; }
"while"         { return WHILE; }
"for"           { return FOR; }
"return"        { return RETURN; }

"cout"          { return COUT; }
"cin"           { return CIN; }
"endl"          { return ENDL; }

"true"          { return TRUE; }
"false"         { return FALSE; }

"++"            { return INCREMENT; }
"--"            { return DECREMENT; }
"=="            { return EQ; }
"!="            { return NE; }
">="            { return GE; }
"<="            { return LE; }
"&&"            { return AND; }
"||"            { return OR; }
"<<"            { return INSERTION; }
">>"            { return EXTRACTION; }

"+"             { return PLUS; }
"-"             { return MINUS; }
"*"             { return MULTIPLY; }
"/"             { return DIVIDE; }
"%"             { return MODULO; }
"="             { return ASSIGN; }
">"             { return GT; }
"<"             { return LT; }
"!"             { return NOT; }

";"             { return SEMICOLON; }
","             { return COMMA; }
"("             { return LPAREN; }
")"             { return RPAREN; }
"{"             { return LBRACE; }
"}"             { return RBRACE; }

{NUMBER}        { yylval.str = strdup(yytext); return NUMBER; }
{STRING}        { yylval.str = strdup(yytext); return STRING_LITERAL; }
{CHARACTER}     { yylval.str = strdup(yytext); return CHAR_LITERAL; }
{IDENTIFIER}    { yylval.str = strdup(yytext); return IDENTIFIER; }

"//".*          { /* Ignore single-line comments */ }
"/*"([^*]|\*+[^*/])*\*+"/" { /* Ignore block comments */ }

[ \t\r\n]+      { /* Ignore whitespace */ }

. {
    fprintf(stderr, "Lexical error at line %d: %s\n", yylineno, yytext);
    return INVALID;
}

%%
