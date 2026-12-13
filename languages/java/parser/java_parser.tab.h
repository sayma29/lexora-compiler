/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison interface for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

#ifndef YY_YY_LANGUAGES_JAVA_PARSER_JAVA_PARSER_TAB_H_INCLUDED
# define YY_YY_LANGUAGES_JAVA_PARSER_JAVA_PARSER_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif
/* "%code requires" blocks.  */
#line 37 "languages/java/parser/java_parser.y"

#include "../ast/java_ast.h"

#line 53 "languages/java/parser/java_parser.tab.h"

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    JAVA_IDENTIFIER = 258,         /* JAVA_IDENTIFIER  */
    JAVA_NUMBER = 259,             /* JAVA_NUMBER  */
    JAVA_STRING = 260,             /* JAVA_STRING  */
    JAVA_INT = 261,                /* JAVA_INT  */
    JAVA_FLOAT = 262,              /* JAVA_FLOAT  */
    JAVA_DOUBLE = 263,             /* JAVA_DOUBLE  */
    JAVA_BOOLEAN = 264,            /* JAVA_BOOLEAN  */
    JAVA_CHAR = 265,               /* JAVA_CHAR  */
    JAVA_STRING_TYPE = 266,        /* JAVA_STRING_TYPE  */
    JAVA_VOID = 267,               /* JAVA_VOID  */
    JAVA_IF = 268,                 /* JAVA_IF  */
    JAVA_ELSE = 269,               /* JAVA_ELSE  */
    JAVA_WHILE = 270,              /* JAVA_WHILE  */
    JAVA_FOR = 271,                /* JAVA_FOR  */
    JAVA_RETURN = 272,             /* JAVA_RETURN  */
    JAVA_CLASS = 273,              /* JAVA_CLASS  */
    JAVA_PUBLIC = 274,             /* JAVA_PUBLIC  */
    JAVA_STATIC = 275,             /* JAVA_STATIC  */
    JAVA_TRUE = 276,               /* JAVA_TRUE  */
    JAVA_FALSE = 277,              /* JAVA_FALSE  */
    JAVA_NULL = 278,               /* JAVA_NULL  */
    JAVA_SYSTEM = 279,             /* JAVA_SYSTEM  */
    JAVA_OUT = 280,                /* JAVA_OUT  */
    JAVA_PRINT = 281,              /* JAVA_PRINT  */
    JAVA_PRINTLN = 282,            /* JAVA_PRINTLN  */
    JAVA_PLUS = 283,               /* JAVA_PLUS  */
    JAVA_MINUS = 284,              /* JAVA_MINUS  */
    JAVA_MULTIPLY = 285,           /* JAVA_MULTIPLY  */
    JAVA_DIVIDE = 286,             /* JAVA_DIVIDE  */
    JAVA_MODULO = 287,             /* JAVA_MODULO  */
    JAVA_ASSIGN = 288,             /* JAVA_ASSIGN  */
    JAVA_EQUAL = 289,              /* JAVA_EQUAL  */
    JAVA_NOT_EQUAL = 290,          /* JAVA_NOT_EQUAL  */
    JAVA_LESS = 291,               /* JAVA_LESS  */
    JAVA_GREATER = 292,            /* JAVA_GREATER  */
    JAVA_LESS_EQUAL = 293,         /* JAVA_LESS_EQUAL  */
    JAVA_GREATER_EQUAL = 294,      /* JAVA_GREATER_EQUAL  */
    JAVA_INCREMENT = 295,          /* JAVA_INCREMENT  */
    JAVA_DECREMENT = 296,          /* JAVA_DECREMENT  */
    JAVA_AND = 297,                /* JAVA_AND  */
    JAVA_OR = 298,                 /* JAVA_OR  */
    JAVA_NOT = 299,                /* JAVA_NOT  */
    JAVA_LPAREN = 300,             /* JAVA_LPAREN  */
    JAVA_RPAREN = 301,             /* JAVA_RPAREN  */
    JAVA_LBRACE = 302,             /* JAVA_LBRACE  */
    JAVA_RBRACE = 303,             /* JAVA_RBRACE  */
    JAVA_LBRACKET = 304,           /* JAVA_LBRACKET  */
    JAVA_RBRACKET = 305,           /* JAVA_RBRACKET  */
    JAVA_SEMICOLON = 306,          /* JAVA_SEMICOLON  */
    JAVA_COMMA = 307,              /* JAVA_COMMA  */
    JAVA_DOT = 308,                /* JAVA_DOT  */
    JAVA_UNKNOWN = 309,            /* JAVA_UNKNOWN  */
    UMINUS = 310                   /* UMINUS  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 41 "languages/java/parser/java_parser.y"

    char *text;
    JavaNode *node;

#line 130 "languages/java/parser/java_parser.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_LANGUAGES_JAVA_PARSER_JAVA_PARSER_TAB_H_INCLUDED  */
