/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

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

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 2 "languages/java/parser/java_parser.y"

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

#line 106 "languages/java/parser/java_parser.tab.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

#include "java_parser.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_JAVA_IDENTIFIER = 3,            /* JAVA_IDENTIFIER  */
  YYSYMBOL_JAVA_NUMBER = 4,                /* JAVA_NUMBER  */
  YYSYMBOL_JAVA_STRING = 5,                /* JAVA_STRING  */
  YYSYMBOL_JAVA_INT = 6,                   /* JAVA_INT  */
  YYSYMBOL_JAVA_FLOAT = 7,                 /* JAVA_FLOAT  */
  YYSYMBOL_JAVA_DOUBLE = 8,                /* JAVA_DOUBLE  */
  YYSYMBOL_JAVA_BOOLEAN = 9,               /* JAVA_BOOLEAN  */
  YYSYMBOL_JAVA_CHAR = 10,                 /* JAVA_CHAR  */
  YYSYMBOL_JAVA_STRING_TYPE = 11,          /* JAVA_STRING_TYPE  */
  YYSYMBOL_JAVA_VOID = 12,                 /* JAVA_VOID  */
  YYSYMBOL_JAVA_IF = 13,                   /* JAVA_IF  */
  YYSYMBOL_JAVA_ELSE = 14,                 /* JAVA_ELSE  */
  YYSYMBOL_JAVA_WHILE = 15,                /* JAVA_WHILE  */
  YYSYMBOL_JAVA_FOR = 16,                  /* JAVA_FOR  */
  YYSYMBOL_JAVA_RETURN = 17,               /* JAVA_RETURN  */
  YYSYMBOL_JAVA_CLASS = 18,                /* JAVA_CLASS  */
  YYSYMBOL_JAVA_PUBLIC = 19,               /* JAVA_PUBLIC  */
  YYSYMBOL_JAVA_STATIC = 20,               /* JAVA_STATIC  */
  YYSYMBOL_JAVA_TRUE = 21,                 /* JAVA_TRUE  */
  YYSYMBOL_JAVA_FALSE = 22,                /* JAVA_FALSE  */
  YYSYMBOL_JAVA_NULL = 23,                 /* JAVA_NULL  */
  YYSYMBOL_JAVA_SYSTEM = 24,               /* JAVA_SYSTEM  */
  YYSYMBOL_JAVA_OUT = 25,                  /* JAVA_OUT  */
  YYSYMBOL_JAVA_PRINT = 26,                /* JAVA_PRINT  */
  YYSYMBOL_JAVA_PRINTLN = 27,              /* JAVA_PRINTLN  */
  YYSYMBOL_JAVA_PLUS = 28,                 /* JAVA_PLUS  */
  YYSYMBOL_JAVA_MINUS = 29,                /* JAVA_MINUS  */
  YYSYMBOL_JAVA_MULTIPLY = 30,             /* JAVA_MULTIPLY  */
  YYSYMBOL_JAVA_DIVIDE = 31,               /* JAVA_DIVIDE  */
  YYSYMBOL_JAVA_MODULO = 32,               /* JAVA_MODULO  */
  YYSYMBOL_JAVA_ASSIGN = 33,               /* JAVA_ASSIGN  */
  YYSYMBOL_JAVA_EQUAL = 34,                /* JAVA_EQUAL  */
  YYSYMBOL_JAVA_NOT_EQUAL = 35,            /* JAVA_NOT_EQUAL  */
  YYSYMBOL_JAVA_LESS = 36,                 /* JAVA_LESS  */
  YYSYMBOL_JAVA_GREATER = 37,              /* JAVA_GREATER  */
  YYSYMBOL_JAVA_LESS_EQUAL = 38,           /* JAVA_LESS_EQUAL  */
  YYSYMBOL_JAVA_GREATER_EQUAL = 39,        /* JAVA_GREATER_EQUAL  */
  YYSYMBOL_JAVA_INCREMENT = 40,            /* JAVA_INCREMENT  */
  YYSYMBOL_JAVA_DECREMENT = 41,            /* JAVA_DECREMENT  */
  YYSYMBOL_JAVA_AND = 42,                  /* JAVA_AND  */
  YYSYMBOL_JAVA_OR = 43,                   /* JAVA_OR  */
  YYSYMBOL_JAVA_NOT = 44,                  /* JAVA_NOT  */
  YYSYMBOL_JAVA_LPAREN = 45,               /* JAVA_LPAREN  */
  YYSYMBOL_JAVA_RPAREN = 46,               /* JAVA_RPAREN  */
  YYSYMBOL_JAVA_LBRACE = 47,               /* JAVA_LBRACE  */
  YYSYMBOL_JAVA_RBRACE = 48,               /* JAVA_RBRACE  */
  YYSYMBOL_JAVA_LBRACKET = 49,             /* JAVA_LBRACKET  */
  YYSYMBOL_JAVA_RBRACKET = 50,             /* JAVA_RBRACKET  */
  YYSYMBOL_JAVA_SEMICOLON = 51,            /* JAVA_SEMICOLON  */
  YYSYMBOL_JAVA_COMMA = 52,                /* JAVA_COMMA  */
  YYSYMBOL_JAVA_DOT = 53,                  /* JAVA_DOT  */
  YYSYMBOL_JAVA_UNKNOWN = 54,              /* JAVA_UNKNOWN  */
  YYSYMBOL_UMINUS = 55,                    /* UMINUS  */
  YYSYMBOL_YYACCEPT = 56,                  /* $accept  */
  YYSYMBOL_program = 57,                   /* program  */
  YYSYMBOL_class_body = 58,                /* class_body  */
  YYSYMBOL_main_method = 59,               /* main_method  */
  YYSYMBOL_block = 60,                     /* block  */
  YYSYMBOL_statements = 61,                /* statements  */
  YYSYMBOL_statement = 62,                 /* statement  */
  YYSYMBOL_data_type = 63,                 /* data_type  */
  YYSYMBOL_declaration = 64,               /* declaration  */
  YYSYMBOL_declaration_core = 65,          /* declaration_core  */
  YYSYMBOL_assignment = 66,                /* assignment  */
  YYSYMBOL_assignment_core = 67,           /* assignment_core  */
  YYSYMBOL_if_statement = 68,              /* if_statement  */
  YYSYMBOL_while_statement = 69,           /* while_statement  */
  YYSYMBOL_for_initializer = 70,           /* for_initializer  */
  YYSYMBOL_optional_expression = 71,       /* optional_expression  */
  YYSYMBOL_for_update = 72,                /* for_update  */
  YYSYMBOL_for_statement = 73,             /* for_statement  */
  YYSYMBOL_output_statement = 74,          /* output_statement  */
  YYSYMBOL_return_statement = 75,          /* return_statement  */
  YYSYMBOL_expression = 76                 /* expression  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_uint8 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if !defined yyoverflow

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* !defined yyoverflow */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  4
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   238

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  56
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  21
/* YYNRULES -- Number of rules.  */
#define YYNRULES  66
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  139

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   310


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,    92,    92,   107,   114,   125,   137,   141,   153,   157,
     161,   162,   163,   167,   171,   175,   179,   183,   190,   191,
     192,   193,   194,   195,   199,   206,   228,   253,   260,   274,
     283,   298,   310,   314,   318,   325,   329,   336,   340,   344,
     355,   369,   390,   401,   415,   427,   438,   449,   460,   464,
     468,   472,   476,   480,   484,   488,   492,   496,   500,   504,
     508,   512,   516,   520,   524,   528,   532
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if YYDEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "JAVA_IDENTIFIER",
  "JAVA_NUMBER", "JAVA_STRING", "JAVA_INT", "JAVA_FLOAT", "JAVA_DOUBLE",
  "JAVA_BOOLEAN", "JAVA_CHAR", "JAVA_STRING_TYPE", "JAVA_VOID", "JAVA_IF",
  "JAVA_ELSE", "JAVA_WHILE", "JAVA_FOR", "JAVA_RETURN", "JAVA_CLASS",
  "JAVA_PUBLIC", "JAVA_STATIC", "JAVA_TRUE", "JAVA_FALSE", "JAVA_NULL",
  "JAVA_SYSTEM", "JAVA_OUT", "JAVA_PRINT", "JAVA_PRINTLN", "JAVA_PLUS",
  "JAVA_MINUS", "JAVA_MULTIPLY", "JAVA_DIVIDE", "JAVA_MODULO",
  "JAVA_ASSIGN", "JAVA_EQUAL", "JAVA_NOT_EQUAL", "JAVA_LESS",
  "JAVA_GREATER", "JAVA_LESS_EQUAL", "JAVA_GREATER_EQUAL",
  "JAVA_INCREMENT", "JAVA_DECREMENT", "JAVA_AND", "JAVA_OR", "JAVA_NOT",
  "JAVA_LPAREN", "JAVA_RPAREN", "JAVA_LBRACE", "JAVA_RBRACE",
  "JAVA_LBRACKET", "JAVA_RBRACKET", "JAVA_SEMICOLON", "JAVA_COMMA",
  "JAVA_DOT", "JAVA_UNKNOWN", "UMINUS", "$accept", "program", "class_body",
  "main_method", "block", "statements", "statement", "data_type",
  "declaration", "declaration_core", "assignment", "assignment_core",
  "if_statement", "while_statement", "for_initializer",
  "optional_expression", "for_update", "for_statement", "output_statement",
  "return_statement", "expression", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-53)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     -16,    -5,    22,    30,   -53,   -13,    33,    29,     5,   -53,
      50,   -53,    57,    24,    62,    25,    21,    88,    52,    47,
     -53,   -53,    48,    60,   -53,   -53,   -53,   -53,   -53,   -53,
      58,    61,    65,    63,    49,   -53,   -53,   -53,   106,   -53,
      66,   -53,    73,   -53,   -53,   -53,   -53,   -53,    63,    74,
      77,    63,    63,     1,   -53,   -53,   -53,   -53,   -53,   -53,
      63,    63,    63,    78,   160,   111,   110,   -53,   -53,   160,
     -53,   -53,   -11,    84,   114,   -53,   -53,    93,   -53,   -53,
     103,   -53,    63,    63,    63,    63,    63,    63,    63,    63,
      63,    63,    63,    63,    63,    95,    63,    47,    47,    63,
     -53,   206,   206,   -53,   -53,   -53,    51,    51,   203,   203,
     203,   203,   191,   176,     3,   160,   148,   -53,   104,   118,
     121,    47,   164,    63,    63,   -53,    64,   -53,   128,   122,
     141,   -53,   -53,    47,   130,   131,   -53,   -53,   -53
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,     0,     0,     0,     1,     0,     0,     0,     0,     3,
       0,     2,     0,     0,     0,     0,     0,     0,     0,     0,
       6,     4,     0,     0,    18,    19,    20,    21,    22,    23,
       0,     0,     0,    35,     0,     5,    17,     7,     0,     8,
       0,     9,     0,    12,    13,    14,    15,    16,     0,     0,
       0,     0,     0,    32,    47,    45,    46,    48,    49,    50,
       0,     0,     0,     0,    36,     0,    25,    24,    27,    28,
      10,    11,     0,     0,     0,    33,    34,     0,    65,    64,
       0,    44,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    35,
      66,    51,    52,    53,    54,    55,    60,    61,    56,    57,
      58,    59,    62,    63,     0,    26,    29,    31,     0,     0,
       0,     0,    37,     0,     0,    30,     0,    38,     0,     0,
       0,    39,    40,     0,     0,     0,    41,    43,    42
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
     -53,   -53,   -53,   -53,   -22,   -53,   -53,   -53,   -53,   132,
     -53,   -52,   -53,   -53,   -53,    87,   -53,   -53,   -53,   -53,
     -46
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,     2,     8,     9,    21,    22,    37,    38,    39,    40,
      41,    42,    43,    44,    77,    63,   128,    45,    46,    47,
      64
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_uint8 yytable[] =
{
      36,    76,    69,     1,    74,    72,    73,    24,    25,    26,
      27,    28,    29,     3,    78,    79,    80,    82,    83,    84,
      85,    86,     4,    87,    88,    89,    90,    91,    92,   119,
     120,    93,    94,     5,     6,    97,   101,   102,   103,   104,
     105,   106,   107,   108,   109,   110,   111,   112,   113,    10,
     115,    23,     7,    11,    24,    25,    26,    27,    28,    29,
      13,    30,    12,    31,    32,    33,    54,    55,    56,    14,
     127,    17,    34,    15,    16,   116,   117,   129,   130,    82,
      83,    84,    85,    86,    57,    58,    59,    89,    90,    91,
      92,    18,    60,    48,    20,    20,    35,    48,    19,   125,
      49,    50,    65,    51,   131,   132,    52,    61,    62,    66,
      53,   136,    82,    83,    84,    85,    86,    67,    87,    88,
      89,    90,    91,    92,    68,    70,    93,    94,    71,    81,
      98,    82,    83,    84,    85,    86,    95,    87,    88,    89,
      90,    91,    92,    96,    99,    93,    94,    48,   114,   100,
      82,    83,    84,    85,    86,   122,    87,    88,    89,    90,
      91,    92,   121,   123,    93,    94,   124,   126,   134,    82,
      83,    84,    85,    86,   133,    87,    88,    89,    90,    91,
      92,   137,   138,    93,    94,    75,   118,   135,    82,    83,
      84,    85,    86,     0,    87,    88,    89,    90,    91,    92,
       0,     0,    93,    94,    82,    83,    84,    85,    86,     0,
      87,    88,    89,    90,    91,    92,     0,     0,    93,    82,
      83,    84,    85,    86,     0,    87,    88,    89,    90,    91,
      92,    82,    83,    84,    85,    86,    84,    85,    86
};

static const yytype_int16 yycheck[] =
{
      22,    53,    48,    19,     3,    51,    52,     6,     7,     8,
       9,    10,    11,    18,    60,    61,    62,    28,    29,    30,
      31,    32,     0,    34,    35,    36,    37,    38,    39,    26,
      27,    42,    43,     3,    47,    46,    82,    83,    84,    85,
      86,    87,    88,    89,    90,    91,    92,    93,    94,    20,
      96,     3,    19,    48,     6,     7,     8,     9,    10,    11,
       3,    13,    12,    15,    16,    17,     3,     4,     5,    45,
     122,    50,    24,    11,    49,    97,    98,   123,   124,    28,
      29,    30,    31,    32,    21,    22,    23,    36,    37,    38,
      39,     3,    29,    33,    47,    47,    48,    33,    46,   121,
      40,    41,    53,    45,    40,    41,    45,    44,    45,     3,
      45,   133,    28,    29,    30,    31,    32,    51,    34,    35,
      36,    37,    38,    39,    51,    51,    42,    43,    51,    51,
      46,    28,    29,    30,    31,    32,    25,    34,    35,    36,
      37,    38,    39,    33,    51,    42,    43,    33,    53,    46,
      28,    29,    30,    31,    32,    51,    34,    35,    36,    37,
      38,    39,    14,    45,    42,    43,    45,     3,    46,    28,
      29,    30,    31,    32,    46,    34,    35,    36,    37,    38,
      39,    51,    51,    42,    43,    53,    99,    46,    28,    29,
      30,    31,    32,    -1,    34,    35,    36,    37,    38,    39,
      -1,    -1,    42,    43,    28,    29,    30,    31,    32,    -1,
      34,    35,    36,    37,    38,    39,    -1,    -1,    42,    28,
      29,    30,    31,    32,    -1,    34,    35,    36,    37,    38,
      39,    28,    29,    30,    31,    32,    30,    31,    32
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,    19,    57,    18,     0,     3,    47,    19,    58,    59,
      20,    48,    12,     3,    45,    11,    49,    50,     3,    46,
      47,    60,    61,     3,     6,     7,     8,     9,    10,    11,
      13,    15,    16,    17,    24,    48,    60,    62,    63,    64,
      65,    66,    67,    68,    69,    73,    74,    75,    33,    40,
      41,    45,    45,    45,     3,     4,     5,    21,    22,    23,
      29,    44,    45,    71,    76,    53,     3,    51,    51,    76,
      51,    51,    76,    76,     3,    65,    67,    70,    76,    76,
      76,    51,    28,    29,    30,    31,    32,    34,    35,    36,
      37,    38,    39,    42,    43,    25,    33,    46,    46,    51,
      46,    76,    76,    76,    76,    76,    76,    76,    76,    76,
      76,    76,    76,    76,    53,    76,    60,    60,    71,    26,
      27,    14,    51,    45,    45,    60,     3,    67,    72,    76,
      76,    40,    41,    46,    46,    46,    60,    51,    51
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    56,    57,    58,    59,    60,    61,    61,    62,    62,
      62,    62,    62,    62,    62,    62,    62,    62,    63,    63,
      63,    63,    63,    63,    64,    65,    65,    66,    67,    68,
      68,    69,    70,    70,    70,    71,    71,    72,    72,    72,
      72,    73,    74,    74,    75,    76,    76,    76,    76,    76,
      76,    76,    76,    76,    76,    76,    76,    76,    76,    76,
      76,    76,    76,    76,    76,    76,    76
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     6,     1,    11,     3,     0,     2,     1,     1,
       3,     3,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     2,     2,     4,     2,     3,     5,
       7,     5,     0,     1,     1,     0,     1,     0,     1,     2,
       2,     9,     9,     9,     3,     1,     1,     1,     1,     1,
       1,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     2,     2,     3
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif






/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* program: JAVA_PUBLIC JAVA_CLASS JAVA_IDENTIFIER JAVA_LBRACE class_body JAVA_RBRACE  */
#line 94 "languages/java/parser/java_parser.y"
    {
        java_root = make_node(
            JAVA_NODE_PROGRAM,
            (yyvsp[-3].text),
            (yyvsp[-1].node),
            NULL
        );

        free((yyvsp[-3].text));
    }
#line 1293 "languages/java/parser/java_parser.tab.c"
    break;

  case 3: /* class_body: main_method  */
#line 108 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = (yyvsp[0].node);
    }
#line 1301 "languages/java/parser/java_parser.tab.c"
    break;

  case 4: /* main_method: JAVA_PUBLIC JAVA_STATIC JAVA_VOID JAVA_IDENTIFIER JAVA_LPAREN JAVA_STRING_TYPE JAVA_LBRACKET JAVA_RBRACKET JAVA_IDENTIFIER JAVA_RPAREN block  */
#line 117 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = (yyvsp[0].node);
        free((yyvsp[-7].text));
        free((yyvsp[-2].text));
    }
#line 1311 "languages/java/parser/java_parser.tab.c"
    break;

  case 5: /* block: JAVA_LBRACE statements JAVA_RBRACE  */
#line 126 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = make_node(
            JAVA_NODE_BLOCK,
            "BLOCK",
            (yyvsp[-1].node),
            NULL
        );
    }
#line 1324 "languages/java/parser/java_parser.tab.c"
    break;

  case 6: /* statements: %empty  */
#line 138 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = NULL;
    }
#line 1332 "languages/java/parser/java_parser.tab.c"
    break;

  case 7: /* statements: statements statement  */
#line 142 "languages/java/parser/java_parser.y"
    {
        if (!(yyvsp[-1].node)) {
            (yyval.node) = (yyvsp[0].node);
        } else {
            java_append_node((yyvsp[-1].node), (yyvsp[0].node));
            (yyval.node) = (yyvsp[-1].node);
        }
    }
#line 1345 "languages/java/parser/java_parser.tab.c"
    break;

  case 8: /* statement: declaration  */
#line 154 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = (yyvsp[0].node);
    }
#line 1353 "languages/java/parser/java_parser.tab.c"
    break;

  case 9: /* statement: assignment  */
#line 158 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = (yyvsp[0].node);
    }
#line 1361 "languages/java/parser/java_parser.tab.c"
    break;

  case 10: /* statement: JAVA_IDENTIFIER JAVA_INCREMENT JAVA_SEMICOLON  */
#line 161 "languages/java/parser/java_parser.y"
                                                  { (yyval.node) = make_node(JAVA_NODE_ASSIGNMENT, "INCREMENT", make_node(JAVA_NODE_EXPRESSION, (yyvsp[-2].text), NULL, NULL), NULL); free((yyvsp[-2].text)); }
#line 1367 "languages/java/parser/java_parser.tab.c"
    break;

  case 11: /* statement: JAVA_IDENTIFIER JAVA_DECREMENT JAVA_SEMICOLON  */
#line 162 "languages/java/parser/java_parser.y"
                                                  { (yyval.node) = make_node(JAVA_NODE_ASSIGNMENT, "DECREMENT", make_node(JAVA_NODE_EXPRESSION, (yyvsp[-2].text), NULL, NULL), NULL); free((yyvsp[-2].text)); }
#line 1373 "languages/java/parser/java_parser.tab.c"
    break;

  case 12: /* statement: if_statement  */
#line 164 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = (yyvsp[0].node);
    }
#line 1381 "languages/java/parser/java_parser.tab.c"
    break;

  case 13: /* statement: while_statement  */
#line 168 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = (yyvsp[0].node);
    }
#line 1389 "languages/java/parser/java_parser.tab.c"
    break;

  case 14: /* statement: for_statement  */
#line 172 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = (yyvsp[0].node);
    }
#line 1397 "languages/java/parser/java_parser.tab.c"
    break;

  case 15: /* statement: output_statement  */
#line 176 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = (yyvsp[0].node);
    }
#line 1405 "languages/java/parser/java_parser.tab.c"
    break;

  case 16: /* statement: return_statement  */
#line 180 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = (yyvsp[0].node);
    }
#line 1413 "languages/java/parser/java_parser.tab.c"
    break;

  case 17: /* statement: block  */
#line 184 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = (yyvsp[0].node);
    }
#line 1421 "languages/java/parser/java_parser.tab.c"
    break;

  case 18: /* data_type: JAVA_INT  */
#line 190 "languages/java/parser/java_parser.y"
                   { (yyval.text) = copy_text("int"); }
#line 1427 "languages/java/parser/java_parser.tab.c"
    break;

  case 19: /* data_type: JAVA_FLOAT  */
#line 191 "languages/java/parser/java_parser.y"
                   { (yyval.text) = copy_text("float"); }
#line 1433 "languages/java/parser/java_parser.tab.c"
    break;

  case 20: /* data_type: JAVA_DOUBLE  */
#line 192 "languages/java/parser/java_parser.y"
                   { (yyval.text) = copy_text("double"); }
#line 1439 "languages/java/parser/java_parser.tab.c"
    break;

  case 21: /* data_type: JAVA_BOOLEAN  */
#line 193 "languages/java/parser/java_parser.y"
                   { (yyval.text) = copy_text("boolean"); }
#line 1445 "languages/java/parser/java_parser.tab.c"
    break;

  case 22: /* data_type: JAVA_CHAR  */
#line 194 "languages/java/parser/java_parser.y"
                   { (yyval.text) = copy_text("char"); }
#line 1451 "languages/java/parser/java_parser.tab.c"
    break;

  case 23: /* data_type: JAVA_STRING_TYPE  */
#line 195 "languages/java/parser/java_parser.y"
                     { (yyval.text) = copy_text("String"); }
#line 1457 "languages/java/parser/java_parser.tab.c"
    break;

  case 24: /* declaration: declaration_core JAVA_SEMICOLON  */
#line 200 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = (yyvsp[-1].node);
    }
#line 1465 "languages/java/parser/java_parser.tab.c"
    break;

  case 25: /* declaration_core: data_type JAVA_IDENTIFIER  */
#line 207 "languages/java/parser/java_parser.y"
    {
        char buffer[256];

        snprintf(
            buffer,
            sizeof(buffer),
            "%s %s",
            (yyvsp[-1].text),
            (yyvsp[0].text)
        );

        (yyval.node) = make_node(
            JAVA_NODE_DECLARATION,
            buffer,
            NULL,
            NULL
        );

        free((yyvsp[-1].text));
        free((yyvsp[0].text));
    }
#line 1491 "languages/java/parser/java_parser.tab.c"
    break;

  case 26: /* declaration_core: data_type JAVA_IDENTIFIER JAVA_ASSIGN expression  */
#line 229 "languages/java/parser/java_parser.y"
    {
        char buffer[256];

        snprintf(
            buffer,
            sizeof(buffer),
            "%s %s",
            (yyvsp[-3].text),
            (yyvsp[-2].text)
        );

        (yyval.node) = make_node(
            JAVA_NODE_DECLARATION,
            buffer,
            (yyvsp[0].node),
            NULL
        );

        free((yyvsp[-3].text));
        free((yyvsp[-2].text));
    }
#line 1517 "languages/java/parser/java_parser.tab.c"
    break;

  case 27: /* assignment: assignment_core JAVA_SEMICOLON  */
#line 254 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = (yyvsp[-1].node);
    }
#line 1525 "languages/java/parser/java_parser.tab.c"
    break;

  case 28: /* assignment_core: JAVA_IDENTIFIER JAVA_ASSIGN expression  */
#line 261 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = make_node(
            JAVA_NODE_ASSIGNMENT,
            (yyvsp[-2].text),
            (yyvsp[0].node),
            NULL
        );

        free((yyvsp[-2].text));
    }
#line 1540 "languages/java/parser/java_parser.tab.c"
    break;

  case 29: /* if_statement: JAVA_IF JAVA_LPAREN expression JAVA_RPAREN block  */
#line 275 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = make_node(
            JAVA_NODE_IF,
            "IF",
            (yyvsp[-2].node),
            (yyvsp[0].node)
        );
    }
#line 1553 "languages/java/parser/java_parser.tab.c"
    break;

  case 30: /* if_statement: JAVA_IF JAVA_LPAREN expression JAVA_RPAREN block JAVA_ELSE block  */
#line 285 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = make_node(
            JAVA_NODE_IF,
            "IF_ELSE",
            (yyvsp[-4].node),
            (yyvsp[-2].node)
        );

        (yyval.node)->third = (yyvsp[0].node);
    }
#line 1568 "languages/java/parser/java_parser.tab.c"
    break;

  case 31: /* while_statement: JAVA_WHILE JAVA_LPAREN expression JAVA_RPAREN block  */
#line 299 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = make_node(
            JAVA_NODE_WHILE,
            "WHILE",
            (yyvsp[-2].node),
            (yyvsp[0].node)
        );
    }
#line 1581 "languages/java/parser/java_parser.tab.c"
    break;

  case 32: /* for_initializer: %empty  */
#line 311 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = NULL;
    }
#line 1589 "languages/java/parser/java_parser.tab.c"
    break;

  case 33: /* for_initializer: declaration_core  */
#line 315 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = (yyvsp[0].node);
    }
#line 1597 "languages/java/parser/java_parser.tab.c"
    break;

  case 34: /* for_initializer: assignment_core  */
#line 319 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = (yyvsp[0].node);
    }
#line 1605 "languages/java/parser/java_parser.tab.c"
    break;

  case 35: /* optional_expression: %empty  */
#line 326 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = NULL;
    }
#line 1613 "languages/java/parser/java_parser.tab.c"
    break;

  case 36: /* optional_expression: expression  */
#line 330 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = (yyvsp[0].node);
    }
#line 1621 "languages/java/parser/java_parser.tab.c"
    break;

  case 37: /* for_update: %empty  */
#line 337 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = NULL;
    }
#line 1629 "languages/java/parser/java_parser.tab.c"
    break;

  case 38: /* for_update: assignment_core  */
#line 341 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = (yyvsp[0].node);
    }
#line 1637 "languages/java/parser/java_parser.tab.c"
    break;

  case 39: /* for_update: JAVA_IDENTIFIER JAVA_INCREMENT  */
#line 345 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = make_node(
            JAVA_NODE_ASSIGNMENT,
            "INCREMENT",
            make_node(JAVA_NODE_EXPRESSION, (yyvsp[-1].text), NULL, NULL),
            NULL
        );

        free((yyvsp[-1].text));
    }
#line 1652 "languages/java/parser/java_parser.tab.c"
    break;

  case 40: /* for_update: JAVA_IDENTIFIER JAVA_DECREMENT  */
#line 356 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = make_node(
            JAVA_NODE_ASSIGNMENT,
            "DECREMENT",
            make_node(JAVA_NODE_EXPRESSION, (yyvsp[-1].text), NULL, NULL),
            NULL
        );

        free((yyvsp[-1].text));
    }
#line 1667 "languages/java/parser/java_parser.tab.c"
    break;

  case 41: /* for_statement: JAVA_FOR JAVA_LPAREN for_initializer JAVA_SEMICOLON optional_expression JAVA_SEMICOLON for_update JAVA_RPAREN block  */
#line 373 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = make_node(
            JAVA_NODE_FOR,
            "FOR",
            (yyvsp[-6].node),
            (yyvsp[-4].node)
        );

        (yyval.node)->third = (yyvsp[0].node);

        if ((yyvsp[0].node)) {
            (yyvsp[0].node)->right = (yyvsp[-2].node);
        }
    }
#line 1686 "languages/java/parser/java_parser.tab.c"
    break;

  case 42: /* output_statement: JAVA_SYSTEM JAVA_DOT JAVA_OUT JAVA_DOT JAVA_PRINTLN JAVA_LPAREN expression JAVA_RPAREN JAVA_SEMICOLON  */
#line 393 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = make_node(
            JAVA_NODE_OUTPUT,
            "PRINTLN",
            (yyvsp[-2].node),
            NULL
        );
    }
#line 1699 "languages/java/parser/java_parser.tab.c"
    break;

  case 43: /* output_statement: JAVA_SYSTEM JAVA_DOT JAVA_OUT JAVA_DOT JAVA_PRINT JAVA_LPAREN expression JAVA_RPAREN JAVA_SEMICOLON  */
#line 404 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = make_node(
            JAVA_NODE_OUTPUT,
            "PRINT",
            (yyvsp[-2].node),
            NULL
        );
    }
#line 1712 "languages/java/parser/java_parser.tab.c"
    break;

  case 44: /* return_statement: JAVA_RETURN optional_expression JAVA_SEMICOLON  */
#line 416 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = make_node(
            JAVA_NODE_RETURN,
            "RETURN",
            (yyvsp[-1].node),
            NULL
        );
    }
#line 1725 "languages/java/parser/java_parser.tab.c"
    break;

  case 45: /* expression: JAVA_NUMBER  */
#line 428 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = make_node(
            JAVA_NODE_EXPRESSION,
            (yyvsp[0].text),
            NULL,
            NULL
        );

        free((yyvsp[0].text));
    }
#line 1740 "languages/java/parser/java_parser.tab.c"
    break;

  case 46: /* expression: JAVA_STRING  */
#line 439 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = make_node(
            JAVA_NODE_EXPRESSION,
            (yyvsp[0].text),
            NULL,
            NULL
        );

        free((yyvsp[0].text));
    }
#line 1755 "languages/java/parser/java_parser.tab.c"
    break;

  case 47: /* expression: JAVA_IDENTIFIER  */
#line 450 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = make_node(
            JAVA_NODE_EXPRESSION,
            (yyvsp[0].text),
            NULL,
            NULL
        );

        free((yyvsp[0].text));
    }
#line 1770 "languages/java/parser/java_parser.tab.c"
    break;

  case 48: /* expression: JAVA_TRUE  */
#line 461 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = make_node(JAVA_NODE_EXPRESSION, "true", NULL, NULL);
    }
#line 1778 "languages/java/parser/java_parser.tab.c"
    break;

  case 49: /* expression: JAVA_FALSE  */
#line 465 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = make_node(JAVA_NODE_EXPRESSION, "false", NULL, NULL);
    }
#line 1786 "languages/java/parser/java_parser.tab.c"
    break;

  case 50: /* expression: JAVA_NULL  */
#line 469 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = make_node(JAVA_NODE_EXPRESSION, "null", NULL, NULL);
    }
#line 1794 "languages/java/parser/java_parser.tab.c"
    break;

  case 51: /* expression: expression JAVA_PLUS expression  */
#line 473 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = make_node(JAVA_NODE_EXPRESSION, "+", (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1802 "languages/java/parser/java_parser.tab.c"
    break;

  case 52: /* expression: expression JAVA_MINUS expression  */
#line 477 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = make_node(JAVA_NODE_EXPRESSION, "-", (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1810 "languages/java/parser/java_parser.tab.c"
    break;

  case 53: /* expression: expression JAVA_MULTIPLY expression  */
#line 481 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = make_node(JAVA_NODE_EXPRESSION, "*", (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1818 "languages/java/parser/java_parser.tab.c"
    break;

  case 54: /* expression: expression JAVA_DIVIDE expression  */
#line 485 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = make_node(JAVA_NODE_EXPRESSION, "/", (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1826 "languages/java/parser/java_parser.tab.c"
    break;

  case 55: /* expression: expression JAVA_MODULO expression  */
#line 489 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = make_node(JAVA_NODE_EXPRESSION, "%", (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1834 "languages/java/parser/java_parser.tab.c"
    break;

  case 56: /* expression: expression JAVA_LESS expression  */
#line 493 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = make_node(JAVA_NODE_EXPRESSION, "<", (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1842 "languages/java/parser/java_parser.tab.c"
    break;

  case 57: /* expression: expression JAVA_GREATER expression  */
#line 497 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = make_node(JAVA_NODE_EXPRESSION, ">", (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1850 "languages/java/parser/java_parser.tab.c"
    break;

  case 58: /* expression: expression JAVA_LESS_EQUAL expression  */
#line 501 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = make_node(JAVA_NODE_EXPRESSION, "<=", (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1858 "languages/java/parser/java_parser.tab.c"
    break;

  case 59: /* expression: expression JAVA_GREATER_EQUAL expression  */
#line 505 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = make_node(JAVA_NODE_EXPRESSION, ">=", (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1866 "languages/java/parser/java_parser.tab.c"
    break;

  case 60: /* expression: expression JAVA_EQUAL expression  */
#line 509 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = make_node(JAVA_NODE_EXPRESSION, "==", (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1874 "languages/java/parser/java_parser.tab.c"
    break;

  case 61: /* expression: expression JAVA_NOT_EQUAL expression  */
#line 513 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = make_node(JAVA_NODE_EXPRESSION, "!=", (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1882 "languages/java/parser/java_parser.tab.c"
    break;

  case 62: /* expression: expression JAVA_AND expression  */
#line 517 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = make_node(JAVA_NODE_EXPRESSION, "&&", (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1890 "languages/java/parser/java_parser.tab.c"
    break;

  case 63: /* expression: expression JAVA_OR expression  */
#line 521 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = make_node(JAVA_NODE_EXPRESSION, "||", (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1898 "languages/java/parser/java_parser.tab.c"
    break;

  case 64: /* expression: JAVA_NOT expression  */
#line 525 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = make_node(JAVA_NODE_EXPRESSION, "!", (yyvsp[0].node), NULL);
    }
#line 1906 "languages/java/parser/java_parser.tab.c"
    break;

  case 65: /* expression: JAVA_MINUS expression  */
#line 529 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = make_node(JAVA_NODE_EXPRESSION, "UMINUS", (yyvsp[0].node), NULL);
    }
#line 1914 "languages/java/parser/java_parser.tab.c"
    break;

  case 66: /* expression: JAVA_LPAREN expression JAVA_RPAREN  */
#line 533 "languages/java/parser/java_parser.y"
    {
        (yyval.node) = (yyvsp[-1].node);
    }
#line 1922 "languages/java/parser/java_parser.tab.c"
    break;


#line 1926 "languages/java/parser/java_parser.tab.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      yyerror (YY_("syntax error"));
    }

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 538 "languages/java/parser/java_parser.y"


void yyerror(const char *message) {
    fprintf(stderr, "Java Parser Error: %s\n", message);
}

int java_parse(void) {
    return yyparse();
}
