%option noyywrap
%option yylineno

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../parser/java_parser.tab.h"
%}

DIGIT       [0-9]
LETTER      [a-zA-Z_]
IDENTIFIER  {LETTER}({LETTER}|{DIGIT})*
NUMBER      {DIGIT}+(\.{DIGIT}+)?
STRING      \"([^\"\\]|\\.)*\"

%%

[ \t\r\n]+                 ;
"//".*                     ;
"/*"([^*]|\*+[^*/])*\*+"/" ;

"int"                      { return JAVA_INT; }
"float"                    { return JAVA_FLOAT; }
"double"                   { return JAVA_DOUBLE; }
"boolean"                  { return JAVA_BOOLEAN; }
"char"                     { return JAVA_CHAR; }
"String"                   { return JAVA_STRING_TYPE; }
"void"                     { return JAVA_VOID; }

"if"                       { return JAVA_IF; }
"else"                     { return JAVA_ELSE; }
"while"                    { return JAVA_WHILE; }
"for"                      { return JAVA_FOR; }
"return"                   { return JAVA_RETURN; }

"class"                    { return JAVA_CLASS; }
"public"                   { return JAVA_PUBLIC; }
"static"                   { return JAVA_STATIC; }

"true"                     { return JAVA_TRUE; }
"false"                    { return JAVA_FALSE; }
"null"                     { return JAVA_NULL; }

"System"                   { return JAVA_SYSTEM; }
"out"                      { return JAVA_OUT; }
"print"                    { return JAVA_PRINT; }
"println"                  { return JAVA_PRINTLN; }

"++"                       { return JAVA_INCREMENT; }
"--"                       { return JAVA_DECREMENT; }

"=="                       { return JAVA_EQUAL; }
"!="                       { return JAVA_NOT_EQUAL; }
"<="                       { return JAVA_LESS_EQUAL; }
">="                       { return JAVA_GREATER_EQUAL; }

"&&"                       { return JAVA_AND; }
"||"                       { return JAVA_OR; }

"+"                        { return JAVA_PLUS; }
"-"                        { return JAVA_MINUS; }
"*"                        { return JAVA_MULTIPLY; }
"/"                        { return JAVA_DIVIDE; }
"%"                        { return JAVA_MODULO; }

"="                        { return JAVA_ASSIGN; }
"<"                        { return JAVA_LESS; }
">"                        { return JAVA_GREATER; }
"!"                        { return JAVA_NOT; }

"("                        { return JAVA_LPAREN; }
")"                        { return JAVA_RPAREN; }
"{"                        { return JAVA_LBRACE; }
"}"                        { return JAVA_RBRACE; }
"["                        { return JAVA_LBRACKET; }
"]"                        { return JAVA_RBRACKET; }

";"                        { return JAVA_SEMICOLON; }
","                        { return JAVA_COMMA; }
"."                        { return JAVA_DOT; }

{STRING} {
    yylval.text = strdup(yytext);
    return JAVA_STRING;
}

{NUMBER} {
    yylval.text = strdup(yytext);
    return JAVA_NUMBER;
}

{IDENTIFIER} {
    yylval.text = strdup(yytext);
    return JAVA_IDENTIFIER;
}

\'([^\'\\]|\\.)\' {
    fprintf(stderr, "Java Lexer: Character literals are not supported yet (line %d)\n", yylineno);
    return JAVA_UNKNOWN;
}

. {
    fprintf(
        stderr,
        "Java Lexer Error: Unknown character '%s' at line %d\n",
        yytext,
        yylineno
    );
    return JAVA_UNKNOWN;
}

%%