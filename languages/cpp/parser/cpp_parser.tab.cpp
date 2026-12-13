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
#line 5 "languages/cpp/parser/cpp_parser.y"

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

#line 115 "languages/cpp/parser/cpp_parser.tab.cpp"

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

#include "cpp_parser.tab.hpp"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_IDENTIFIER = 3,                 /* IDENTIFIER  */
  YYSYMBOL_NUMBER = 4,                     /* NUMBER  */
  YYSYMBOL_STRING_LITERAL = 5,             /* STRING_LITERAL  */
  YYSYMBOL_CHAR_LITERAL = 6,               /* CHAR_LITERAL  */
  YYSYMBOL_INT = 7,                        /* INT  */
  YYSYMBOL_FLOAT = 8,                      /* FLOAT  */
  YYSYMBOL_DOUBLE = 9,                     /* DOUBLE  */
  YYSYMBOL_CHAR = 10,                      /* CHAR  */
  YYSYMBOL_BOOL = 11,                      /* BOOL  */
  YYSYMBOL_VOID = 12,                      /* VOID  */
  YYSYMBOL_IF = 13,                        /* IF  */
  YYSYMBOL_ELSE = 14,                      /* ELSE  */
  YYSYMBOL_WHILE = 15,                     /* WHILE  */
  YYSYMBOL_FOR = 16,                       /* FOR  */
  YYSYMBOL_RETURN = 17,                    /* RETURN  */
  YYSYMBOL_COUT = 18,                      /* COUT  */
  YYSYMBOL_CIN = 19,                       /* CIN  */
  YYSYMBOL_ENDL = 20,                      /* ENDL  */
  YYSYMBOL_TRUE = 21,                      /* TRUE  */
  YYSYMBOL_FALSE = 22,                     /* FALSE  */
  YYSYMBOL_ASSIGN = 23,                    /* ASSIGN  */
  YYSYMBOL_PLUS = 24,                      /* PLUS  */
  YYSYMBOL_MINUS = 25,                     /* MINUS  */
  YYSYMBOL_MULTIPLY = 26,                  /* MULTIPLY  */
  YYSYMBOL_DIVIDE = 27,                    /* DIVIDE  */
  YYSYMBOL_MODULO = 28,                    /* MODULO  */
  YYSYMBOL_INCREMENT = 29,                 /* INCREMENT  */
  YYSYMBOL_DECREMENT = 30,                 /* DECREMENT  */
  YYSYMBOL_EQ = 31,                        /* EQ  */
  YYSYMBOL_NE = 32,                        /* NE  */
  YYSYMBOL_GT = 33,                        /* GT  */
  YYSYMBOL_LT = 34,                        /* LT  */
  YYSYMBOL_GE = 35,                        /* GE  */
  YYSYMBOL_LE = 36,                        /* LE  */
  YYSYMBOL_AND = 37,                       /* AND  */
  YYSYMBOL_OR = 38,                        /* OR  */
  YYSYMBOL_NOT = 39,                       /* NOT  */
  YYSYMBOL_INSERTION = 40,                 /* INSERTION  */
  YYSYMBOL_EXTRACTION = 41,                /* EXTRACTION  */
  YYSYMBOL_SEMICOLON = 42,                 /* SEMICOLON  */
  YYSYMBOL_COMMA = 43,                     /* COMMA  */
  YYSYMBOL_LPAREN = 44,                    /* LPAREN  */
  YYSYMBOL_RPAREN = 45,                    /* RPAREN  */
  YYSYMBOL_LBRACE = 46,                    /* LBRACE  */
  YYSYMBOL_RBRACE = 47,                    /* RBRACE  */
  YYSYMBOL_INVALID = 48,                   /* INVALID  */
  YYSYMBOL_LOWER_THAN_ELSE = 49,           /* LOWER_THAN_ELSE  */
  YYSYMBOL_UMINUS = 50,                    /* UMINUS  */
  YYSYMBOL_YYACCEPT = 51,                  /* $accept  */
  YYSYMBOL_program = 52,                   /* program  */
  YYSYMBOL_function = 53,                  /* function  */
  YYSYMBOL_block = 54,                     /* block  */
  YYSYMBOL_statement_list = 55,            /* statement_list  */
  YYSYMBOL_statement = 56,                 /* statement  */
  YYSYMBOL_declaration = 57,               /* declaration  */
  YYSYMBOL_assignment = 58,                /* assignment  */
  YYSYMBOL_if_statement = 59,              /* if_statement  */
  YYSYMBOL_while_statement = 60,           /* while_statement  */
  YYSYMBOL_for_statement = 61,             /* for_statement  */
  YYSYMBOL_for_init = 62,                  /* for_init  */
  YYSYMBOL_for_update = 63,                /* for_update  */
  YYSYMBOL_optional_expression = 64,       /* optional_expression  */
  YYSYMBOL_output_statement = 65,          /* output_statement  */
  YYSYMBOL_output_items = 66,              /* output_items  */
  YYSYMBOL_output_item = 67,               /* output_item  */
  YYSYMBOL_input_statement = 68,           /* input_statement  */
  YYSYMBOL_return_statement = 69,          /* return_statement  */
  YYSYMBOL_expression = 70                 /* expression  */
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
#define YYFINAL  7
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   384

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  51
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  20
/* YYNRULES -- Number of rules.  */
#define YYNRULES  74
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  157

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   305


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
      45,    46,    47,    48,    49,    50
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,    99,    99,   107,   112,   120,   127,   136,   143,   144,
     145,   146,   147,   148,   149,   150,   151,   155,   161,   167,
     173,   179,   185,   191,   197,   203,   209,   218,   223,   229,
     238,   242,   251,   258,   290,   296,   301,   308,   314,   320,
     325,   332,   336,   345,   352,   356,   364,   369,   373,   380,
     388,   392,   399,   404,   409,   414,   418,   422,   426,   430,
     434,   438,   442,   446,   450,   454,   458,   462,   466,   470,
     474,   478,   482,   486,   492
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
  "\"end of file\"", "error", "\"invalid token\"", "IDENTIFIER", "NUMBER",
  "STRING_LITERAL", "CHAR_LITERAL", "INT", "FLOAT", "DOUBLE", "CHAR",
  "BOOL", "VOID", "IF", "ELSE", "WHILE", "FOR", "RETURN", "COUT", "CIN",
  "ENDL", "TRUE", "FALSE", "ASSIGN", "PLUS", "MINUS", "MULTIPLY", "DIVIDE",
  "MODULO", "INCREMENT", "DECREMENT", "EQ", "NE", "GT", "LT", "GE", "LE",
  "AND", "OR", "NOT", "INSERTION", "EXTRACTION", "SEMICOLON", "COMMA",
  "LPAREN", "RPAREN", "LBRACE", "RBRACE", "INVALID", "LOWER_THAN_ELSE",
  "UMINUS", "$accept", "program", "function", "block", "statement_list",
  "statement", "declaration", "assignment", "if_statement",
  "while_statement", "for_statement", "for_init", "for_update",
  "optional_expression", "output_statement", "output_items", "output_item",
  "input_statement", "return_statement", "expression", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-25)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
      26,    -1,    10,    14,   -25,    -5,     4,   -25,    11,    12,
      -2,    -2,   -25,   -25,   -25,    77,   -18,    55,    57,    76,
      78,    79,    53,    54,    58,   100,    43,    64,   -25,   -25,
     -25,   -25,   -25,   -25,   -25,   -25,   -25,   -25,   -25,   107,
      65,    66,   -20,   -17,   -16,   -15,   -14,   107,   107,    39,
       0,   -25,   -25,   -25,   -25,   107,   107,   -25,   107,   173,
      15,    96,   192,   -25,   -25,   107,   -25,   107,   -25,   107,
     -25,   107,   -25,   107,   -25,   128,   143,    86,   109,    72,
     -25,   -25,   -25,   -25,   158,   107,   107,   107,   107,   107,
     107,   107,   107,   107,   107,   107,   107,   107,   -25,   -25,
     -25,    13,   -25,   306,    73,   -25,   211,   230,   249,   268,
     287,    -2,    -2,   107,    93,   107,   -25,    24,    24,   -25,
     -25,   -25,   348,   348,    50,    50,    50,    50,   335,   321,
      15,   -25,   -25,   -25,   -25,   -25,   -25,   -25,   104,   -25,
     306,   107,    84,   306,   -25,    -2,   306,   116,   -25,   -13,
      75,   107,   -25,   -25,    -2,   306,   -25
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,     0,     0,     0,     2,     0,     0,     1,     0,     0,
       0,     0,     7,     3,     4,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     5,    16,
       6,     8,     9,    10,    11,    12,    13,    14,    15,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    36,
      53,    52,    54,    55,    56,     0,     0,    51,     0,     0,
       0,     0,     0,    28,    29,     0,    17,     0,    19,     0,
      21,     0,    23,     0,    25,     0,     0,     0,     0,     0,
      73,    74,    72,    71,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    50,    46,
      48,     0,    44,    47,     0,    27,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    42,    57,    58,    59,    60,
      61,    62,    63,    64,    65,    66,    67,    68,    69,    70,
       0,    43,    49,    18,    20,    22,    24,    26,    30,    32,
      35,     0,     0,    41,    45,     0,    34,    40,    31,     0,
       0,     0,    37,    38,     0,    39,    33
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -25,   -25,   -25,   -11,   -25,   -25,   -25,   -25,   -25,   -25,
     -25,   -25,   -25,   -25,   -25,   -25,     1,   -25,   -25,   -24
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,     3,     4,    13,    15,    30,    31,    32,    33,    34,
      35,    79,   150,   142,    36,   101,   102,    37,    38,   103
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_uint8 yytable[] =
{
      14,    59,     5,    65,    29,    39,    67,    69,    71,    73,
     151,    40,    41,     6,     7,    62,   152,   153,    50,    51,
      99,    52,    66,    75,    76,    68,    70,    72,    74,    80,
      81,    82,    83,     1,    84,   100,    53,    54,     2,     8,
      55,   106,    77,   107,    12,   108,    78,   109,     9,   110,
      87,    88,    89,   130,    56,   131,    10,    11,    42,    58,
      43,   117,   118,   119,   120,   121,   122,   123,   124,   125,
     126,   127,   128,   129,    85,    86,    87,    88,    89,    44,
      16,    45,    46,    60,    17,    18,    19,    20,    21,   140,
      22,   143,    23,    24,    25,    26,    27,    47,    48,   104,
     138,   139,    49,    50,    51,    61,    52,    63,    64,   113,
      50,    51,   114,    52,   115,   132,   141,   146,   145,   149,
     154,    53,    54,    12,    28,    55,   147,   155,    53,    54,
       0,   144,    55,     0,   148,     0,     0,     0,     0,    56,
       0,     0,    57,   156,    58,     0,    56,     0,     0,     0,
       0,    58,    85,    86,    87,    88,    89,     0,     0,    90,
      91,    92,    93,    94,    95,    96,    97,    85,    86,    87,
      88,    89,     0,   111,    90,    91,    92,    93,    94,    95,
      96,    97,    85,    86,    87,    88,    89,     0,   112,    90,
      91,    92,    93,    94,    95,    96,    97,    85,    86,    87,
      88,    89,     0,   116,    90,    91,    92,    93,    94,    95,
      96,    97,     0,     0,     0,    98,    85,    86,    87,    88,
      89,     0,     0,    90,    91,    92,    93,    94,    95,    96,
      97,     0,     0,     0,   105,    85,    86,    87,    88,    89,
       0,     0,    90,    91,    92,    93,    94,    95,    96,    97,
       0,     0,     0,   133,    85,    86,    87,    88,    89,     0,
       0,    90,    91,    92,    93,    94,    95,    96,    97,     0,
       0,     0,   134,    85,    86,    87,    88,    89,     0,     0,
      90,    91,    92,    93,    94,    95,    96,    97,     0,     0,
       0,   135,    85,    86,    87,    88,    89,     0,     0,    90,
      91,    92,    93,    94,    95,    96,    97,     0,     0,     0,
     136,    85,    86,    87,    88,    89,     0,     0,    90,    91,
      92,    93,    94,    95,    96,    97,     0,     0,     0,   137,
      85,    86,    87,    88,    89,     0,     0,    90,    91,    92,
      93,    94,    95,    96,    97,    85,    86,    87,    88,    89,
       0,     0,    90,    91,    92,    93,    94,    95,    96,    85,
      86,    87,    88,    89,     0,     0,    90,    91,    92,    93,
      94,    95,    85,    86,    87,    88,    89,     0,     0,     0,
       0,    92,    93,    94,    95
};

static const yytype_int16 yycheck[] =
{
      11,    25,     3,    23,    15,    23,    23,    23,    23,    23,
      23,    29,    30,     3,     0,    39,    29,    30,     3,     4,
       5,     6,    42,    47,    48,    42,    42,    42,    42,    29,
      30,    55,    56,     7,    58,    20,    21,    22,    12,    44,
      25,    65,     3,    67,    46,    69,     7,    71,    44,    73,
      26,    27,    28,    40,    39,    42,    45,    45,     3,    44,
       3,    85,    86,    87,    88,    89,    90,    91,    92,    93,
      94,    95,    96,    97,    24,    25,    26,    27,    28,     3,
       3,     3,     3,    40,     7,     8,     9,    10,    11,   113,
      13,   115,    15,    16,    17,    18,    19,    44,    44,     3,
     111,   112,    44,     3,     4,    41,     6,    42,    42,    23,
       3,     4,     3,     6,    42,    42,    23,   141,    14,     3,
      45,    21,    22,    46,    47,    25,    42,   151,    21,    22,
      -1,   130,    25,    -1,   145,    -1,    -1,    -1,    -1,    39,
      -1,    -1,    42,   154,    44,    -1,    39,    -1,    -1,    -1,
      -1,    44,    24,    25,    26,    27,    28,    -1,    -1,    31,
      32,    33,    34,    35,    36,    37,    38,    24,    25,    26,
      27,    28,    -1,    45,    31,    32,    33,    34,    35,    36,
      37,    38,    24,    25,    26,    27,    28,    -1,    45,    31,
      32,    33,    34,    35,    36,    37,    38,    24,    25,    26,
      27,    28,    -1,    45,    31,    32,    33,    34,    35,    36,
      37,    38,    -1,    -1,    -1,    42,    24,    25,    26,    27,
      28,    -1,    -1,    31,    32,    33,    34,    35,    36,    37,
      38,    -1,    -1,    -1,    42,    24,    25,    26,    27,    28,
      -1,    -1,    31,    32,    33,    34,    35,    36,    37,    38,
      -1,    -1,    -1,    42,    24,    25,    26,    27,    28,    -1,
      -1,    31,    32,    33,    34,    35,    36,    37,    38,    -1,
      -1,    -1,    42,    24,    25,    26,    27,    28,    -1,    -1,
      31,    32,    33,    34,    35,    36,    37,    38,    -1,    -1,
      -1,    42,    24,    25,    26,    27,    28,    -1,    -1,    31,
      32,    33,    34,    35,    36,    37,    38,    -1,    -1,    -1,
      42,    24,    25,    26,    27,    28,    -1,    -1,    31,    32,
      33,    34,    35,    36,    37,    38,    -1,    -1,    -1,    42,
      24,    25,    26,    27,    28,    -1,    -1,    31,    32,    33,
      34,    35,    36,    37,    38,    24,    25,    26,    27,    28,
      -1,    -1,    31,    32,    33,    34,    35,    36,    37,    24,
      25,    26,    27,    28,    -1,    -1,    31,    32,    33,    34,
      35,    36,    24,    25,    26,    27,    28,    -1,    -1,    -1,
      -1,    33,    34,    35,    36
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     7,    12,    52,    53,     3,     3,     0,    44,    44,
      45,    45,    46,    54,    54,    55,     3,     7,     8,     9,
      10,    11,    13,    15,    16,    17,    18,    19,    47,    54,
      56,    57,    58,    59,    60,    61,    65,    68,    69,    23,
      29,    30,     3,     3,     3,     3,     3,    44,    44,    44,
       3,     4,     6,    21,    22,    25,    39,    42,    44,    70,
      40,    41,    70,    42,    42,    23,    42,    23,    42,    23,
      42,    23,    42,    23,    42,    70,    70,     3,     7,    62,
      29,    30,    70,    70,    70,    24,    25,    26,    27,    28,
      31,    32,    33,    34,    35,    36,    37,    38,    42,     5,
      20,    66,    67,    70,     3,    42,    70,    70,    70,    70,
      70,    45,    45,    23,     3,    42,    45,    70,    70,    70,
      70,    70,    70,    70,    70,    70,    70,    70,    70,    70,
      40,    42,    42,    42,    42,    42,    42,    42,    54,    54,
      70,    23,    64,    70,    67,    14,    70,    42,    54,     3,
      63,    23,    29,    30,    45,    70,    54
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    51,    52,    53,    53,    54,    55,    55,    56,    56,
      56,    56,    56,    56,    56,    56,    56,    57,    57,    57,
      57,    57,    57,    57,    57,    57,    57,    58,    58,    58,
      59,    59,    60,    61,    62,    62,    62,    63,    63,    63,
      63,    64,    64,    65,    66,    66,    67,    67,    67,    68,
      69,    69,    70,    70,    70,    70,    70,    70,    70,    70,
      70,    70,    70,    70,    70,    70,    70,    70,    70,    70,
      70,    70,    70,    70,    70
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     5,     5,     3,     2,     0,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     3,     5,     3,
       5,     3,     5,     3,     5,     3,     5,     4,     3,     3,
       5,     7,     5,     9,     4,     3,     0,     2,     2,     3,
       0,     1,     0,     4,     1,     3,     1,     1,     1,     4,
       3,     2,     1,     1,     1,     1,     1,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     2,     2,     2,     2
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
  case 2: /* program: function  */
#line 100 "languages/cpp/parser/cpp_parser.y"
    {
        cpp_root = make_node(CPP_NODE_PROGRAM, "PROGRAM", (yyvsp[0].node), NULL);
        (yyval.node) = cpp_root;
    }
#line 1320 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 3: /* function: INT IDENTIFIER LPAREN RPAREN block  */
#line 108 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = make_node(CPP_NODE_BLOCK, (yyvsp[-3].str), (yyvsp[0].node), NULL);
        free((yyvsp[-3].str));
    }
#line 1329 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 4: /* function: VOID IDENTIFIER LPAREN RPAREN block  */
#line 113 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = make_node(CPP_NODE_BLOCK, (yyvsp[-3].str), (yyvsp[0].node), NULL);
        free((yyvsp[-3].str));
    }
#line 1338 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 5: /* block: LBRACE statement_list RBRACE  */
#line 121 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = make_node(CPP_NODE_BLOCK, "BLOCK", (yyvsp[-1].node), NULL);
    }
#line 1346 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 6: /* statement_list: statement_list statement  */
#line 128 "languages/cpp/parser/cpp_parser.y"
    {
        if (!(yyvsp[-1].node))
            (yyval.node) = (yyvsp[0].node);
        else {
            (yyval.node) = (yyvsp[-1].node);
            append_node((yyval.node), (yyvsp[0].node));
        }
    }
#line 1359 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 7: /* statement_list: %empty  */
#line 137 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = NULL;
    }
#line 1367 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 8: /* statement: declaration  */
#line 143 "languages/cpp/parser/cpp_parser.y"
                       { (yyval.node) = (yyvsp[0].node); }
#line 1373 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 9: /* statement: assignment  */
#line 144 "languages/cpp/parser/cpp_parser.y"
                       { (yyval.node) = (yyvsp[0].node); }
#line 1379 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 10: /* statement: if_statement  */
#line 145 "languages/cpp/parser/cpp_parser.y"
                       { (yyval.node) = (yyvsp[0].node); }
#line 1385 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 11: /* statement: while_statement  */
#line 146 "languages/cpp/parser/cpp_parser.y"
                       { (yyval.node) = (yyvsp[0].node); }
#line 1391 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 12: /* statement: for_statement  */
#line 147 "languages/cpp/parser/cpp_parser.y"
                       { (yyval.node) = (yyvsp[0].node); }
#line 1397 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 13: /* statement: output_statement  */
#line 148 "languages/cpp/parser/cpp_parser.y"
                       { (yyval.node) = (yyvsp[0].node); }
#line 1403 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 14: /* statement: input_statement  */
#line 149 "languages/cpp/parser/cpp_parser.y"
                       { (yyval.node) = (yyvsp[0].node); }
#line 1409 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 15: /* statement: return_statement  */
#line 150 "languages/cpp/parser/cpp_parser.y"
                       { (yyval.node) = (yyvsp[0].node); }
#line 1415 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 16: /* statement: block  */
#line 151 "languages/cpp/parser/cpp_parser.y"
                       { (yyval.node) = (yyvsp[0].node); }
#line 1421 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 17: /* declaration: INT IDENTIFIER SEMICOLON  */
#line 156 "languages/cpp/parser/cpp_parser.y"
    {
        CPPNode *id = make_node(CPP_NODE_EXPRESSION, (yyvsp[-1].str), NULL, NULL);
        (yyval.node) = make_node(CPP_NODE_DECLARATION, "int", NULL, id);
        free((yyvsp[-1].str));
    }
#line 1431 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 18: /* declaration: INT IDENTIFIER ASSIGN expression SEMICOLON  */
#line 162 "languages/cpp/parser/cpp_parser.y"
    {
        CPPNode *id = make_node(CPP_NODE_EXPRESSION, (yyvsp[-3].str), NULL, NULL);
        (yyval.node) = make_node(CPP_NODE_DECLARATION, "int", (yyvsp[-1].node), id);
        free((yyvsp[-3].str));
    }
#line 1441 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 19: /* declaration: FLOAT IDENTIFIER SEMICOLON  */
#line 168 "languages/cpp/parser/cpp_parser.y"
    {
        CPPNode *id = make_node(CPP_NODE_EXPRESSION, (yyvsp[-1].str), NULL, NULL);
        (yyval.node) = make_node(CPP_NODE_DECLARATION, "float", NULL, id);
        free((yyvsp[-1].str));
    }
#line 1451 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 20: /* declaration: FLOAT IDENTIFIER ASSIGN expression SEMICOLON  */
#line 174 "languages/cpp/parser/cpp_parser.y"
    {
        CPPNode *id = make_node(CPP_NODE_EXPRESSION, (yyvsp[-3].str), NULL, NULL);
        (yyval.node) = make_node(CPP_NODE_DECLARATION, "float", (yyvsp[-1].node), id);
        free((yyvsp[-3].str));
    }
#line 1461 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 21: /* declaration: DOUBLE IDENTIFIER SEMICOLON  */
#line 180 "languages/cpp/parser/cpp_parser.y"
    {
        CPPNode *id = make_node(CPP_NODE_EXPRESSION, (yyvsp[-1].str), NULL, NULL);
        (yyval.node) = make_node(CPP_NODE_DECLARATION, "double", NULL, id);
        free((yyvsp[-1].str));
    }
#line 1471 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 22: /* declaration: DOUBLE IDENTIFIER ASSIGN expression SEMICOLON  */
#line 186 "languages/cpp/parser/cpp_parser.y"
    {
        CPPNode *id = make_node(CPP_NODE_EXPRESSION, (yyvsp[-3].str), NULL, NULL);
        (yyval.node) = make_node(CPP_NODE_DECLARATION, "double", (yyvsp[-1].node), id);
        free((yyvsp[-3].str));
    }
#line 1481 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 23: /* declaration: CHAR IDENTIFIER SEMICOLON  */
#line 192 "languages/cpp/parser/cpp_parser.y"
    {
        CPPNode *id = make_node(CPP_NODE_EXPRESSION, (yyvsp[-1].str), NULL, NULL);
        (yyval.node) = make_node(CPP_NODE_DECLARATION, "char", NULL, id);
        free((yyvsp[-1].str));
    }
#line 1491 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 24: /* declaration: CHAR IDENTIFIER ASSIGN expression SEMICOLON  */
#line 198 "languages/cpp/parser/cpp_parser.y"
    {
        CPPNode *id = make_node(CPP_NODE_EXPRESSION, (yyvsp[-3].str), NULL, NULL);
        (yyval.node) = make_node(CPP_NODE_DECLARATION, "char", (yyvsp[-1].node), id);
        free((yyvsp[-3].str));
    }
#line 1501 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 25: /* declaration: BOOL IDENTIFIER SEMICOLON  */
#line 204 "languages/cpp/parser/cpp_parser.y"
    {
        CPPNode *id = make_node(CPP_NODE_EXPRESSION, (yyvsp[-1].str), NULL, NULL);
        (yyval.node) = make_node(CPP_NODE_DECLARATION, "bool", NULL, id);
        free((yyvsp[-1].str));
    }
#line 1511 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 26: /* declaration: BOOL IDENTIFIER ASSIGN expression SEMICOLON  */
#line 210 "languages/cpp/parser/cpp_parser.y"
    {
        CPPNode *id = make_node(CPP_NODE_EXPRESSION, (yyvsp[-3].str), NULL, NULL);
        (yyval.node) = make_node(CPP_NODE_DECLARATION, "bool", (yyvsp[-1].node), id);
        free((yyvsp[-3].str));
    }
#line 1521 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 27: /* assignment: IDENTIFIER ASSIGN expression SEMICOLON  */
#line 219 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = make_node(CPP_NODE_ASSIGNMENT, (yyvsp[-3].str), (yyvsp[-1].node), NULL);
        free((yyvsp[-3].str));
    }
#line 1530 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 28: /* assignment: IDENTIFIER INCREMENT SEMICOLON  */
#line 224 "languages/cpp/parser/cpp_parser.y"
    {
        CPPNode *expr = make_node(CPP_NODE_EXPRESSION, "++", NULL, NULL);
        (yyval.node) = make_node(CPP_NODE_ASSIGNMENT, (yyvsp[-2].str), expr, NULL);
        free((yyvsp[-2].str));
    }
#line 1540 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 29: /* assignment: IDENTIFIER DECREMENT SEMICOLON  */
#line 230 "languages/cpp/parser/cpp_parser.y"
    {
        CPPNode *expr = make_node(CPP_NODE_EXPRESSION, "--", NULL, NULL);
        (yyval.node) = make_node(CPP_NODE_ASSIGNMENT, (yyvsp[-2].str), expr, NULL);
        free((yyvsp[-2].str));
    }
#line 1550 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 30: /* if_statement: IF LPAREN expression RPAREN block  */
#line 239 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = make_node(CPP_NODE_IF, "IF", (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1558 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 31: /* if_statement: IF LPAREN expression RPAREN block ELSE block  */
#line 243 "languages/cpp/parser/cpp_parser.y"
    {
        CPPNode *node = make_node(CPP_NODE_IF, "IF", (yyvsp[-4].node), (yyvsp[-2].node));
        (yyvsp[-2].node)->next = (yyvsp[0].node);
        (yyval.node) = node;
    }
#line 1568 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 32: /* while_statement: WHILE LPAREN expression RPAREN block  */
#line 252 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = make_node(CPP_NODE_WHILE_LOOP, "WHILE", (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1576 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 33: /* for_statement: FOR LPAREN for_init SEMICOLON optional_expression SEMICOLON for_update RPAREN block  */
#line 259 "languages/cpp/parser/cpp_parser.y"
    {
        CPPNode *node = make_node(CPP_NODE_FOR_LOOP, "FOR", (yyvsp[-6].node), (yyvsp[-4].node));

        if ((yyvsp[-4].node)) {
            (yyvsp[-4].node)->next = (yyvsp[-2].node);

            if ((yyvsp[-2].node))
                (yyvsp[-2].node)->next = (yyvsp[0].node);
            else
                (yyvsp[-4].node)->next = (yyvsp[0].node);

        } else if ((yyvsp[-6].node)) {
            (yyvsp[-6].node)->next = (yyvsp[-2].node);

            if ((yyvsp[-2].node))
                (yyvsp[-2].node)->next = (yyvsp[0].node);
            else
                (yyvsp[-6].node)->next = (yyvsp[0].node);

        } else {
            node->right = (yyvsp[-2].node) ? (yyvsp[-2].node) : (yyvsp[0].node);

            if ((yyvsp[-2].node))
                (yyvsp[-2].node)->next = (yyvsp[0].node);
        }

        (yyval.node) = node;
    }
#line 1609 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 34: /* for_init: INT IDENTIFIER ASSIGN expression  */
#line 291 "languages/cpp/parser/cpp_parser.y"
    {
        CPPNode *id = make_node(CPP_NODE_EXPRESSION, (yyvsp[-2].str), NULL, NULL);
        (yyval.node) = make_node(CPP_NODE_DECLARATION, "int", (yyvsp[0].node), id);
        free((yyvsp[-2].str));
    }
#line 1619 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 35: /* for_init: IDENTIFIER ASSIGN expression  */
#line 297 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = make_node(CPP_NODE_ASSIGNMENT, (yyvsp[-2].str), (yyvsp[0].node), NULL);
        free((yyvsp[-2].str));
    }
#line 1628 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 36: /* for_init: %empty  */
#line 302 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = NULL;
    }
#line 1636 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 37: /* for_update: IDENTIFIER INCREMENT  */
#line 309 "languages/cpp/parser/cpp_parser.y"
    {
        CPPNode *id = make_node(CPP_NODE_EXPRESSION, (yyvsp[-1].str), NULL, NULL);
        (yyval.node) = make_node(CPP_NODE_EXPRESSION, "++", id, NULL);
        free((yyvsp[-1].str));
    }
#line 1646 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 38: /* for_update: IDENTIFIER DECREMENT  */
#line 315 "languages/cpp/parser/cpp_parser.y"
    {
        CPPNode *id = make_node(CPP_NODE_EXPRESSION, (yyvsp[-1].str), NULL, NULL);
        (yyval.node) = make_node(CPP_NODE_EXPRESSION, "--", id, NULL);
        free((yyvsp[-1].str));
    }
#line 1656 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 39: /* for_update: IDENTIFIER ASSIGN expression  */
#line 321 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = make_node(CPP_NODE_ASSIGNMENT, (yyvsp[-2].str), (yyvsp[0].node), NULL);
        free((yyvsp[-2].str));
    }
#line 1665 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 40: /* for_update: %empty  */
#line 326 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = NULL;
    }
#line 1673 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 41: /* optional_expression: expression  */
#line 333 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = (yyvsp[0].node);
    }
#line 1681 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 42: /* optional_expression: %empty  */
#line 337 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = NULL;
    }
#line 1689 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 43: /* output_statement: COUT INSERTION output_items SEMICOLON  */
#line 346 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = (yyvsp[-1].node);
    }
#line 1697 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 44: /* output_items: output_item  */
#line 353 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = (yyvsp[0].node);
    }
#line 1705 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 45: /* output_items: output_items INSERTION output_item  */
#line 357 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = (yyvsp[-2].node);
        append_node((yyval.node), (yyvsp[0].node));
    }
#line 1714 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 46: /* output_item: STRING_LITERAL  */
#line 365 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = make_node(CPP_NODE_OUTPUT, (yyvsp[0].str), NULL, NULL);
        free((yyvsp[0].str));
    }
#line 1723 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 47: /* output_item: expression  */
#line 370 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = make_node(CPP_NODE_OUTPUT, "COUT", (yyvsp[0].node), NULL);
    }
#line 1731 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 48: /* output_item: ENDL  */
#line 374 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = make_node(CPP_NODE_OUTPUT, "ENDL", NULL, NULL);
    }
#line 1739 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 49: /* input_statement: CIN EXTRACTION IDENTIFIER SEMICOLON  */
#line 381 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = make_node(CPP_NODE_INPUT, (yyvsp[-1].str), NULL, NULL);
        free((yyvsp[-1].str));
    }
#line 1748 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 50: /* return_statement: RETURN expression SEMICOLON  */
#line 389 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = make_node(CPP_NODE_RETURN, "RETURN", (yyvsp[-1].node), NULL);
    }
#line 1756 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 51: /* return_statement: RETURN SEMICOLON  */
#line 393 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = make_node(CPP_NODE_RETURN, "RETURN", NULL, NULL);
    }
#line 1764 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 52: /* expression: NUMBER  */
#line 400 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = make_node(CPP_NODE_EXPRESSION, (yyvsp[0].str), NULL, NULL);
        free((yyvsp[0].str));
    }
#line 1773 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 53: /* expression: IDENTIFIER  */
#line 405 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = make_node(CPP_NODE_EXPRESSION, (yyvsp[0].str), NULL, NULL);
        free((yyvsp[0].str));
    }
#line 1782 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 54: /* expression: CHAR_LITERAL  */
#line 410 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = make_node(CPP_NODE_EXPRESSION, (yyvsp[0].str), NULL, NULL);
        free((yyvsp[0].str));
    }
#line 1791 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 55: /* expression: TRUE  */
#line 415 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = make_node(CPP_NODE_EXPRESSION, "true", NULL, NULL);
    }
#line 1799 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 56: /* expression: FALSE  */
#line 419 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = make_node(CPP_NODE_EXPRESSION, "false", NULL, NULL);
    }
#line 1807 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 57: /* expression: LPAREN expression RPAREN  */
#line 423 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = (yyvsp[-1].node);
    }
#line 1815 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 58: /* expression: expression PLUS expression  */
#line 427 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = make_node(CPP_NODE_EXPRESSION, "+", (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1823 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 59: /* expression: expression MINUS expression  */
#line 431 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = make_node(CPP_NODE_EXPRESSION, "-", (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1831 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 60: /* expression: expression MULTIPLY expression  */
#line 435 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = make_node(CPP_NODE_EXPRESSION, "*", (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1839 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 61: /* expression: expression DIVIDE expression  */
#line 439 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = make_node(CPP_NODE_EXPRESSION, "/", (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1847 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 62: /* expression: expression MODULO expression  */
#line 443 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = make_node(CPP_NODE_EXPRESSION, "%", (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1855 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 63: /* expression: expression EQ expression  */
#line 447 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = make_node(CPP_NODE_EXPRESSION, "==", (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1863 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 64: /* expression: expression NE expression  */
#line 451 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = make_node(CPP_NODE_EXPRESSION, "!=", (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1871 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 65: /* expression: expression GT expression  */
#line 455 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = make_node(CPP_NODE_EXPRESSION, ">", (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1879 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 66: /* expression: expression LT expression  */
#line 459 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = make_node(CPP_NODE_EXPRESSION, "<", (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1887 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 67: /* expression: expression GE expression  */
#line 463 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = make_node(CPP_NODE_EXPRESSION, ">=", (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1895 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 68: /* expression: expression LE expression  */
#line 467 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = make_node(CPP_NODE_EXPRESSION, "<=", (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1903 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 69: /* expression: expression AND expression  */
#line 471 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = make_node(CPP_NODE_EXPRESSION, "&&", (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1911 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 70: /* expression: expression OR expression  */
#line 475 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = make_node(CPP_NODE_EXPRESSION, "||", (yyvsp[-2].node), (yyvsp[0].node));
    }
#line 1919 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 71: /* expression: NOT expression  */
#line 479 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = make_node(CPP_NODE_EXPRESSION, "!", (yyvsp[0].node), NULL);
    }
#line 1927 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 72: /* expression: MINUS expression  */
#line 483 "languages/cpp/parser/cpp_parser.y"
    {
        (yyval.node) = make_node(CPP_NODE_EXPRESSION, "NEG", (yyvsp[0].node), NULL);
    }
#line 1935 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 73: /* expression: IDENTIFIER INCREMENT  */
#line 487 "languages/cpp/parser/cpp_parser.y"
    {
        CPPNode *id = make_node(CPP_NODE_EXPRESSION, (yyvsp[-1].str), NULL, NULL);
        (yyval.node) = make_node(CPP_NODE_EXPRESSION, "++", id, NULL);
        free((yyvsp[-1].str));
    }
#line 1945 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;

  case 74: /* expression: IDENTIFIER DECREMENT  */
#line 493 "languages/cpp/parser/cpp_parser.y"
    {
        CPPNode *id = make_node(CPP_NODE_EXPRESSION, (yyvsp[-1].str), NULL, NULL);
        (yyval.node) = make_node(CPP_NODE_EXPRESSION, "--", id, NULL);
        free((yyvsp[-1].str));
    }
#line 1955 "languages/cpp/parser/cpp_parser.tab.cpp"
    break;


#line 1959 "languages/cpp/parser/cpp_parser.tab.cpp"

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

#line 500 "languages/cpp/parser/cpp_parser.y"


void yyerror(const char *s) {
    fprintf(stderr, "C++ Parser Error: %s\n", s);
}
