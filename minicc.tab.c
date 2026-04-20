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
#line 1 "minicc.y"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symbol_table.h"
#include "tac.h"
#include "parsetree.h"
#include "optimizer.h"
#include "codegen.h"

SymbolTable symtab;
TACList     taclist;
int         sem_errors = 0;

extern int  yyline;
extern int  yylex(void);
void        yyerror(const char *s);

static char *new_temp(void);
static char *new_label(void);

PTNode *parse_tree_root = NULL;

#define LABEL_STACK_SIZE 64
static char *label_stack[LABEL_STACK_SIZE];
static int   label_top = 0;
static void push_label(const char *l) { label_stack[label_top++] = strdup(l); }
static char *pop_label(void)          { return label_stack[--label_top]; }

#define PT_STACK_SIZE 256
static PTNode *pt_stack[PT_STACK_SIZE];
static int     pt_top = 0;
static void pt_push(PTNode *n) { pt_stack[pt_top++] = n; }
static PTNode *pt_pop(void)    { return pt_stack[--pt_top]; }

#line 107 "minicc.tab.c"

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

#include "minicc.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_INT_NUM = 3,                    /* INT_NUM  */
  YYSYMBOL_CHAR_LITERAL = 4,               /* CHAR_LITERAL  */
  YYSYMBOL_FLOAT_NUM = 5,                  /* FLOAT_NUM  */
  YYSYMBOL_ID = 6,                         /* ID  */
  YYSYMBOL_STRING_LITERAL = 7,             /* STRING_LITERAL  */
  YYSYMBOL_INT = 8,                        /* INT  */
  YYSYMBOL_FLOAT = 9,                      /* FLOAT  */
  YYSYMBOL_CHAR = 10,                      /* CHAR  */
  YYSYMBOL_VOID = 11,                      /* VOID  */
  YYSYMBOL_IF = 12,                        /* IF  */
  YYSYMBOL_ELSE = 13,                      /* ELSE  */
  YYSYMBOL_WHILE = 14,                     /* WHILE  */
  YYSYMBOL_FOR = 15,                       /* FOR  */
  YYSYMBOL_RETURN = 16,                    /* RETURN  */
  YYSYMBOL_PRINTF = 17,                    /* PRINTF  */
  YYSYMBOL_SCANF = 18,                     /* SCANF  */
  YYSYMBOL_PLUS = 19,                      /* PLUS  */
  YYSYMBOL_MINUS = 20,                     /* MINUS  */
  YYSYMBOL_TIMES = 21,                     /* TIMES  */
  YYSYMBOL_DIVIDE = 22,                    /* DIVIDE  */
  YYSYMBOL_ASSIGN = 23,                    /* ASSIGN  */
  YYSYMBOL_EQ = 24,                        /* EQ  */
  YYSYMBOL_NEQ = 25,                       /* NEQ  */
  YYSYMBOL_LT = 26,                        /* LT  */
  YYSYMBOL_GT = 27,                        /* GT  */
  YYSYMBOL_LEQ = 28,                       /* LEQ  */
  YYSYMBOL_GEQ = 29,                       /* GEQ  */
  YYSYMBOL_AND = 30,                       /* AND  */
  YYSYMBOL_OR = 31,                        /* OR  */
  YYSYMBOL_NOT = 32,                       /* NOT  */
  YYSYMBOL_LPAREN = 33,                    /* LPAREN  */
  YYSYMBOL_RPAREN = 34,                    /* RPAREN  */
  YYSYMBOL_LBRACE = 35,                    /* LBRACE  */
  YYSYMBOL_RBRACE = 36,                    /* RBRACE  */
  YYSYMBOL_SEMICOLON = 37,                 /* SEMICOLON  */
  YYSYMBOL_COMMA = 38,                     /* COMMA  */
  YYSYMBOL_UMINUS = 39,                    /* UMINUS  */
  YYSYMBOL_YYACCEPT = 40,                  /* $accept  */
  YYSYMBOL_program = 41,                   /* program  */
  YYSYMBOL_func_list = 42,                 /* func_list  */
  YYSYMBOL_func_ret_type = 43,             /* func_ret_type  */
  YYSYMBOL_func_def = 44,                  /* func_def  */
  YYSYMBOL_45_1 = 45,                      /* $@1  */
  YYSYMBOL_param_list_opt = 46,            /* param_list_opt  */
  YYSYMBOL_param_list = 47,                /* param_list  */
  YYSYMBOL_param = 48,                     /* param  */
  YYSYMBOL_decl_type = 49,                 /* decl_type  */
  YYSYMBOL_stmt_list = 50,                 /* stmt_list  */
  YYSYMBOL_stmt = 51,                      /* stmt  */
  YYSYMBOL_decl_stmt = 52,                 /* decl_stmt  */
  YYSYMBOL_assign_stmt = 53,               /* assign_stmt  */
  YYSYMBOL_if_stmt = 54,                   /* if_stmt  */
  YYSYMBOL_55_2 = 55,                      /* $@2  */
  YYSYMBOL_else_part = 56,                 /* else_part  */
  YYSYMBOL_57_3 = 57,                      /* $@3  */
  YYSYMBOL_while_stmt = 58,                /* while_stmt  */
  YYSYMBOL_59_4 = 59,                      /* $@4  */
  YYSYMBOL_60_5 = 60,                      /* $@5  */
  YYSYMBOL_for_stmt = 61,                  /* for_stmt  */
  YYSYMBOL_62_6 = 62,                      /* $@6  */
  YYSYMBOL_63_7 = 63,                      /* $@7  */
  YYSYMBOL_64_8 = 64,                      /* $@8  */
  YYSYMBOL_for_init = 65,                  /* for_init  */
  YYSYMBOL_for_update = 66,                /* for_update  */
  YYSYMBOL_block = 67,                     /* block  */
  YYSYMBOL_68_9 = 68,                      /* $@9  */
  YYSYMBOL_return_stmt = 69,               /* return_stmt  */
  YYSYMBOL_printf_stmt = 70,               /* printf_stmt  */
  YYSYMBOL_scanf_stmt = 71,                /* scanf_stmt  */
  YYSYMBOL_arg_list = 72,                  /* arg_list  */
  YYSYMBOL_expr = 73                       /* expr  */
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
#define YYFINAL  10
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   313

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  40
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  34
/* YYNRULES -- Number of rules.  */
#define YYNRULES  76
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  144

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   294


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
      35,    36,    37,    38,    39
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,    72,    72,    84,    85,    89,    90,    95,    94,   115,
     115,   116,   116,   118,   127,   127,   127,   130,   131,   135,
     136,   137,   138,   139,   140,   141,   142,   143,   144,   148,
     157,   173,   190,   189,   210,   209,   226,   236,   242,   235,
     263,   269,   279,   262,   300,   311,   321,   325,   335,   340,
     339,   361,   367,   374,   375,   376,   376,   379,   380,   381,
     382,   383,   384,   385,   386,   387,   388,   389,   390,   391,
     392,   394,   395,   403,   404,   405,   406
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
  "\"end of file\"", "error", "\"invalid token\"", "INT_NUM",
  "CHAR_LITERAL", "FLOAT_NUM", "ID", "STRING_LITERAL", "INT", "FLOAT",
  "CHAR", "VOID", "IF", "ELSE", "WHILE", "FOR", "RETURN", "PRINTF",
  "SCANF", "PLUS", "MINUS", "TIMES", "DIVIDE", "ASSIGN", "EQ", "NEQ", "LT",
  "GT", "LEQ", "GEQ", "AND", "OR", "NOT", "LPAREN", "RPAREN", "LBRACE",
  "RBRACE", "SEMICOLON", "COMMA", "UMINUS", "$accept", "program",
  "func_list", "func_ret_type", "func_def", "$@1", "param_list_opt",
  "param_list", "param", "decl_type", "stmt_list", "stmt", "decl_stmt",
  "assign_stmt", "if_stmt", "$@2", "else_part", "$@3", "while_stmt", "$@4",
  "$@5", "for_stmt", "$@6", "$@7", "$@8", "for_init", "for_update",
  "block", "$@9", "return_stmt", "printf_stmt", "scanf_stmt", "arg_list",
  "expr", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-121)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     298,  -121,  -121,  -121,  -121,     2,   298,     8,  -121,  -121,
    -121,  -121,     4,     0,     1,     3,  -121,    34,  -121,     0,
    -121,    21,  -121,  -121,    66,  -121,  -121,  -121,    35,  -121,
      27,  -121,    28,   108,    44,    54,    59,    59,    59,  -121,
    -121,    61,  -121,  -121,  -121,  -121,  -121,  -121,  -121,  -121,
    -121,    -1,    59,    59,    55,    98,  -121,  -121,   136,    59,
      59,  -121,  -121,   192,    20,    59,    59,    59,    59,    59,
      59,    59,    59,    59,    59,    59,    59,  -121,   150,   208,
      59,    67,    87,    57,  -121,   -33,   240,   -31,  -121,    59,
    -121,    12,    12,  -121,  -121,   276,   276,   291,   291,   291,
     291,   265,   253,  -121,  -121,   224,    59,    74,  -121,    63,
      59,    64,   164,    70,  -121,   240,    59,    59,  -121,   240,
    -121,  -121,  -121,    96,    70,   240,   178,  -121,  -121,  -121,
    -121,  -121,   117,    70,   104,  -121,  -121,    93,    83,    59,
    -121,   240,    70,  -121
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,    14,    15,    16,     6,     0,     2,     0,     4,     5,
       1,     3,     0,    10,     0,     9,    12,     0,     7,     0,
      13,     0,    11,    18,     0,    73,    75,    74,    72,    76,
       0,    37,     0,     0,     0,     0,     0,     0,     0,     8,
      28,     0,    17,    19,    20,    21,    22,    23,    24,    25,
      26,     0,     0,     0,     0,    46,    72,    52,     0,     0,
       0,    70,    69,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    27,     0,     0,
       0,     0,     0,     0,    51,     0,    56,     0,    71,     0,
      29,    57,    58,    59,    60,    61,    62,    63,    64,    65,
      66,    67,    68,    31,    32,     0,     0,     0,    40,     0,
       0,     0,     0,     0,    38,    45,     0,     0,    53,    55,
      54,    30,    49,    36,     0,    44,     0,    18,    34,    33,
      39,    41,     0,     0,    48,    50,    35,     0,     0,     0,
      42,    47,     0,    43
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
    -121,  -121,  -121,  -121,   124,  -121,  -121,  -121,   119,   -13,
       9,  -121,  -121,  -121,  -121,  -121,  -121,  -121,  -121,  -121,
    -121,  -121,  -121,  -121,  -121,  -121,  -121,  -120,  -121,  -121,
    -121,  -121,    79,   -21
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,     5,     6,     7,     8,    21,    14,    15,    16,     9,
      24,    42,    43,    44,    45,   113,   129,   133,    46,    54,
     124,    47,   117,   134,   142,    83,   138,   123,   127,    48,
      49,    50,    85,    51
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_uint8 yytable[] =
{
      17,   109,    10,   111,   130,   110,    17,   110,     1,     2,
       3,    41,    58,   136,    12,    61,    62,    63,    65,    66,
      67,    68,   143,    69,    70,    71,    72,    73,    74,    75,
      76,    78,    79,    67,    68,    18,    77,    13,    86,    86,
      20,    19,    82,    89,    91,    92,    93,    94,    95,    96,
      97,    98,    99,   100,   101,   102,    23,    90,    52,   105,
      53,    55,    25,    26,    27,    56,    29,    64,   112,    25,
      26,    27,    28,    29,     1,     2,     3,    59,    30,    36,
      31,    32,    33,    34,    35,   115,    36,    60,    80,   119,
     106,    37,    38,   107,   108,   125,   126,   116,    37,    38,
     118,   120,    39,    40,    81,   122,     1,     2,     3,   128,
     137,    25,    26,    27,    56,    29,   139,   140,   141,    41,
      25,    26,    27,    28,    29,     1,     2,     3,    36,    30,
      11,    31,    32,    33,    34,    35,   132,    36,    22,    87,
      37,    38,     0,     0,     0,    57,     0,     0,     0,    37,
      38,     0,     0,   135,    40,    65,    66,    67,    68,     0,
      69,    70,    71,    72,    73,    74,    75,    76,     0,    65,
      66,    67,    68,    84,    69,    70,    71,    72,    73,    74,
      75,    76,     0,    65,    66,    67,    68,   103,    69,    70,
      71,    72,    73,    74,    75,    76,     0,    65,    66,    67,
      68,   121,    69,    70,    71,    72,    73,    74,    75,    76,
       0,    65,    66,    67,    68,   131,    69,    70,    71,    72,
      73,    74,    75,    76,     0,     0,    88,    65,    66,    67,
      68,     0,    69,    70,    71,    72,    73,    74,    75,    76,
       0,     0,   104,    65,    66,    67,    68,     0,    69,    70,
      71,    72,    73,    74,    75,    76,     0,     0,   114,    65,
      66,    67,    68,     0,    69,    70,    71,    72,    73,    74,
      75,    76,    65,    66,    67,    68,     0,    69,    70,    71,
      72,    73,    74,    75,    65,    66,    67,    68,     0,    69,
      70,    71,    72,    73,    74,    65,    66,    67,    68,     0,
       0,     0,    71,    72,    73,    74,     1,     2,     3,     4,
      65,    66,    67,    68
};

static const yytype_int16 yycheck[] =
{
      13,    34,     0,    34,   124,    38,    19,    38,     8,     9,
      10,    24,    33,   133,     6,    36,    37,    38,    19,    20,
      21,    22,   142,    24,    25,    26,    27,    28,    29,    30,
      31,    52,    53,    21,    22,    34,    37,    33,    59,    60,
       6,    38,    55,    23,    65,    66,    67,    68,    69,    70,
      71,    72,    73,    74,    75,    76,    35,    37,    23,    80,
      33,    33,     3,     4,     5,     6,     7,     6,    89,     3,
       4,     5,     6,     7,     8,     9,    10,    33,    12,    20,
      14,    15,    16,    17,    18,   106,    20,    33,    33,   110,
      23,    32,    33,     6,    37,   116,   117,    23,    32,    33,
      37,    37,    36,    37,     6,    35,     8,     9,    10,    13,
       6,     3,     4,     5,     6,     7,    23,    34,   139,   132,
       3,     4,     5,     6,     7,     8,     9,    10,    20,    12,
       6,    14,    15,    16,    17,    18,   127,    20,    19,    60,
      32,    33,    -1,    -1,    -1,    37,    -1,    -1,    -1,    32,
      33,    -1,    -1,    36,    37,    19,    20,    21,    22,    -1,
      24,    25,    26,    27,    28,    29,    30,    31,    -1,    19,
      20,    21,    22,    37,    24,    25,    26,    27,    28,    29,
      30,    31,    -1,    19,    20,    21,    22,    37,    24,    25,
      26,    27,    28,    29,    30,    31,    -1,    19,    20,    21,
      22,    37,    24,    25,    26,    27,    28,    29,    30,    31,
      -1,    19,    20,    21,    22,    37,    24,    25,    26,    27,
      28,    29,    30,    31,    -1,    -1,    34,    19,    20,    21,
      22,    -1,    24,    25,    26,    27,    28,    29,    30,    31,
      -1,    -1,    34,    19,    20,    21,    22,    -1,    24,    25,
      26,    27,    28,    29,    30,    31,    -1,    -1,    34,    19,
      20,    21,    22,    -1,    24,    25,    26,    27,    28,    29,
      30,    31,    19,    20,    21,    22,    -1,    24,    25,    26,
      27,    28,    29,    30,    19,    20,    21,    22,    -1,    24,
      25,    26,    27,    28,    29,    19,    20,    21,    22,    -1,
      -1,    -1,    26,    27,    28,    29,     8,     9,    10,    11,
      19,    20,    21,    22
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     8,     9,    10,    11,    41,    42,    43,    44,    49,
       0,    44,     6,    33,    46,    47,    48,    49,    34,    38,
       6,    45,    48,    35,    50,     3,     4,     5,     6,     7,
      12,    14,    15,    16,    17,    18,    20,    32,    33,    36,
      37,    49,    51,    52,    53,    54,    58,    61,    69,    70,
      71,    73,    23,    33,    59,    33,     6,    37,    73,    33,
      33,    73,    73,    73,     6,    19,    20,    21,    22,    24,
      25,    26,    27,    28,    29,    30,    31,    37,    73,    73,
      33,     6,    49,    65,    37,    72,    73,    72,    34,    23,
      37,    73,    73,    73,    73,    73,    73,    73,    73,    73,
      73,    73,    73,    37,    34,    73,    23,     6,    37,    34,
      38,    34,    73,    55,    34,    73,    23,    62,    37,    73,
      37,    37,    35,    67,    60,    73,    73,    68,    13,    56,
      67,    37,    50,    57,    63,    36,    67,     6,    66,    23,
      34,    73,    64,    67
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    40,    41,    42,    42,    43,    43,    45,    44,    46,
      46,    47,    47,    48,    49,    49,    49,    50,    50,    51,
      51,    51,    51,    51,    51,    51,    51,    51,    51,    52,
      52,    53,    55,    54,    57,    56,    56,    59,    60,    58,
      62,    63,    64,    61,    65,    65,    65,    66,    66,    68,
      67,    69,    69,    70,    71,    72,    72,    73,    73,    73,
      73,    73,    73,    73,    73,    73,    73,    73,    73,    73,
      73,    73,    73,    73,    73,    73,    73
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     2,     1,     1,     1,     0,     9,     1,
       0,     3,     1,     2,     1,     1,     1,     2,     0,     1,
       1,     1,     1,     1,     1,     1,     1,     2,     1,     3,
       5,     4,     0,     7,     0,     3,     0,     0,     0,     7,
       0,     0,     0,    12,     4,     3,     0,     3,     0,     0,
       4,     3,     2,     5,     5,     3,     1,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     2,
       2,     3,     1,     1,     1,     1,     1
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
  case 2: /* program: func_list  */
#line 73 "minicc.y"
      {
          PTNode *prog = pt_leaf("Program");
          for (int i = 0; i < pt_top; i++)
              if (prog->num_children < MAX_CHILDREN)
                  prog->children[prog->num_children++] = pt_stack[i];
          pt_top = 0;
          parse_tree_root = prog;
      }
#line 1305 "minicc.tab.c"
    break;

  case 5: /* func_ret_type: decl_type  */
#line 89 "minicc.y"
                 { (yyval.sval) = (yyvsp[0].sval); }
#line 1311 "minicc.tab.c"
    break;

  case 6: /* func_ret_type: VOID  */
#line 90 "minicc.y"
                 { (yyval.sval) = "void"; }
#line 1317 "minicc.tab.c"
    break;

  case 7: /* $@1: %empty  */
#line 95 "minicc.y"
      { tac_emit_func(&taclist, (yyvsp[-3].sval)); pt_push(pt_leaf("__MARKER__")); }
#line 1323 "minicc.tab.c"
    break;

  case 8: /* func_def: func_ret_type ID LPAREN param_list_opt RPAREN $@1 LBRACE stmt_list RBRACE  */
#line 97 "minicc.y"
      {
          char label[64];
          snprintf(label, sizeof(label), "FuncDef: %s %s(...)", (yyvsp[-8].sval), (yyvsp[-7].sval));
          PTNode *fn = pt_leaf(label);
          PTNode *tmp[PT_STACK_SIZE];
          int cnt = 0;
          while (pt_top > 0) {
              PTNode *child = pt_pop();
              if (strcmp(child->label, "__MARKER__") == 0) { free(child); break; }
              tmp[cnt++] = child;
          }
          for (int i = cnt - 1; i >= 0; i--)
              if (fn->num_children < MAX_CHILDREN)
                  fn->children[fn->num_children++] = tmp[i];
          pt_push(fn);
      }
#line 1344 "minicc.tab.c"
    break;

  case 13: /* param: decl_type ID  */
#line 119 "minicc.y"
      {
          if (sym_insert(&symtab, (yyvsp[0].sval), (yyvsp[-1].sval), yyline) == -1) {
              fprintf(stderr, "Semantic Error (line %d): Duplicate parameter '%s'\n", yyline, (yyvsp[0].sval));
              sem_errors++;
          }
      }
#line 1355 "minicc.tab.c"
    break;

  case 14: /* decl_type: INT  */
#line 127 "minicc.y"
                { (yyval.sval)="int"; }
#line 1361 "minicc.tab.c"
    break;

  case 15: /* decl_type: FLOAT  */
#line 127 "minicc.y"
                                      { (yyval.sval)="float"; }
#line 1367 "minicc.tab.c"
    break;

  case 16: /* decl_type: CHAR  */
#line 127 "minicc.y"
                                                             { (yyval.sval)="char"; }
#line 1373 "minicc.tab.c"
    break;

  case 17: /* stmt_list: stmt_list stmt  */
#line 130 "minicc.y"
                      { if ((yyvsp[0].pnode)) pt_push((PTNode*)(yyvsp[0].pnode)); }
#line 1379 "minicc.tab.c"
    break;

  case 19: /* stmt: decl_stmt  */
#line 135 "minicc.y"
                   { (yyval.pnode) = (yyvsp[0].pnode); }
#line 1385 "minicc.tab.c"
    break;

  case 20: /* stmt: assign_stmt  */
#line 136 "minicc.y"
                   { (yyval.pnode) = (yyvsp[0].pnode); }
#line 1391 "minicc.tab.c"
    break;

  case 21: /* stmt: if_stmt  */
#line 137 "minicc.y"
                   { (yyval.pnode) = (yyvsp[0].pnode); }
#line 1397 "minicc.tab.c"
    break;

  case 22: /* stmt: while_stmt  */
#line 138 "minicc.y"
                   { (yyval.pnode) = (yyvsp[0].pnode); }
#line 1403 "minicc.tab.c"
    break;

  case 23: /* stmt: for_stmt  */
#line 139 "minicc.y"
                   { (yyval.pnode) = (yyvsp[0].pnode); }
#line 1409 "minicc.tab.c"
    break;

  case 24: /* stmt: return_stmt  */
#line 140 "minicc.y"
                   { (yyval.pnode) = (yyvsp[0].pnode); }
#line 1415 "minicc.tab.c"
    break;

  case 25: /* stmt: printf_stmt  */
#line 141 "minicc.y"
                   { (yyval.pnode) = pt_leaf("printf(...)"); }
#line 1421 "minicc.tab.c"
    break;

  case 26: /* stmt: scanf_stmt  */
#line 142 "minicc.y"
                   { (yyval.pnode) = pt_leaf("scanf(...)");  }
#line 1427 "minicc.tab.c"
    break;

  case 27: /* stmt: expr SEMICOLON  */
#line 143 "minicc.y"
                     { char b[64]; snprintf(b,sizeof(b),"Expr: %s",(yyvsp[-1].sval)); (yyval.pnode) = pt_leaf(b); }
#line 1433 "minicc.tab.c"
    break;

  case 28: /* stmt: SEMICOLON  */
#line 144 "minicc.y"
                   { (yyval.pnode) = NULL; }
#line 1439 "minicc.tab.c"
    break;

  case 29: /* decl_stmt: decl_type ID SEMICOLON  */
#line 149 "minicc.y"
      {
          if (sym_insert(&symtab, (yyvsp[-1].sval), (yyvsp[-2].sval), yyline) == -1) {
              fprintf(stderr, "Semantic Error (line %d): Variable '%s' already declared\n", yyline, (yyvsp[-1].sval));
              sem_errors++;
          }
          char b[64]; snprintf(b, sizeof(b), "Decl: %s %s", (yyvsp[-2].sval), (yyvsp[-1].sval));
          (yyval.pnode) = pt_leaf(b);
      }
#line 1452 "minicc.tab.c"
    break;

  case 30: /* decl_stmt: decl_type ID ASSIGN expr SEMICOLON  */
#line 158 "minicc.y"
      {
          if (sym_insert(&symtab, (yyvsp[-3].sval), (yyvsp[-4].sval), yyline) == -1) {
              fprintf(stderr, "Semantic Error (line %d): Variable '%s' already declared\n", yyline, (yyvsp[-3].sval));
              sem_errors++;
          } else {
              tac_emit_assign(&taclist, (yyvsp[-3].sval), (yyvsp[-1].sval));
              Symbol *s = sym_lookup(&symtab, (yyvsp[-3].sval));
              if (s) s->is_initialized = 1;
          }
          char b[64]; snprintf(b, sizeof(b), "Decl: %s %s = %s", (yyvsp[-4].sval), (yyvsp[-3].sval), (yyvsp[-1].sval));
          (yyval.pnode) = pt_leaf(b);
      }
#line 1469 "minicc.tab.c"
    break;

  case 31: /* assign_stmt: ID ASSIGN expr SEMICOLON  */
#line 174 "minicc.y"
      {
          Symbol *s = sym_lookup(&symtab, (yyvsp[-3].sval));
          if (!s) {
              fprintf(stderr, "Semantic Error (line %d): Undeclared variable '%s'\n", yyline, (yyvsp[-3].sval));
              sem_errors++;
          } else {
              tac_emit_assign(&taclist, (yyvsp[-3].sval), (yyvsp[-1].sval));
              s->is_initialized = 1;
          }
          char b[64]; snprintf(b, sizeof(b), "Assign: %s = %s", (yyvsp[-3].sval), (yyvsp[-1].sval));
          (yyval.pnode) = pt_leaf(b);
      }
#line 1486 "minicc.tab.c"
    break;

  case 32: /* $@2: %empty  */
#line 190 "minicc.y"
      {
          char *lfalse = new_label();
          tac_emit_ifnot_goto(&taclist, (yyvsp[-1].sval), lfalse);
          push_label((yyvsp[-1].sval));
          push_label(lfalse);
      }
#line 1497 "minicc.tab.c"
    break;

  case 33: /* if_stmt: IF LPAREN expr RPAREN $@2 block else_part  */
#line 197 "minicc.y"
      {
          char *cond   = pop_label();
          PTNode *blk  = (PTNode*)(yyvsp[-1].pnode);
          PTNode *els  = (PTNode*)(yyvsp[0].pnode);
          char b[64];
          snprintf(b, sizeof(b), "If: (%s)", cond);
          PTNode *ifnode = pt_node(b, blk, els, NULL);
          (yyval.pnode) = ifnode;
      }
#line 1511 "minicc.tab.c"
    break;

  case 34: /* $@3: %empty  */
#line 210 "minicc.y"
      {
          char *lend   = new_label();
          tac_emit_goto(&taclist, lend);
          char *lfalse = pop_label();
          tac_emit_label(&taclist, lfalse);
          free(lfalse);
          push_label(lend);
      }
#line 1524 "minicc.tab.c"
    break;

  case 35: /* else_part: ELSE $@3 block  */
#line 219 "minicc.y"
      {
          char *lend = pop_label();
          tac_emit_label(&taclist, lend);
          free(lend);
          (yyval.pnode) = pt_node("Else", (PTNode*)(yyvsp[0].pnode), NULL);
      }
#line 1535 "minicc.tab.c"
    break;

  case 36: /* else_part: %empty  */
#line 226 "minicc.y"
      {
          char *lfalse = pop_label();
          tac_emit_label(&taclist, lfalse);
          free(lfalse);
          (yyval.pnode) = NULL;
      }
#line 1546 "minicc.tab.c"
    break;

  case 37: /* $@4: %empty  */
#line 236 "minicc.y"
      {
          char *lcond = new_label();
          tac_emit_label(&taclist, lcond);
          push_label(lcond);
      }
#line 1556 "minicc.tab.c"
    break;

  case 38: /* $@5: %empty  */
#line 242 "minicc.y"
      {
          char *lend = new_label();
          tac_emit_ifnot_goto(&taclist, (yyvsp[-1].sval), lend);
          push_label(lend);
          push_label((yyvsp[-1].sval));
      }
#line 1567 "minicc.tab.c"
    break;

  case 39: /* while_stmt: WHILE $@4 LPAREN expr RPAREN $@5 block  */
#line 249 "minicc.y"
      {
          char *cond  = pop_label();
          char *lend  = pop_label();
          char *lcond = pop_label();
          tac_emit_goto(&taclist, lcond);
          tac_emit_label(&taclist, lend);
          free(lend); free(lcond);
          char b[64]; snprintf(b, sizeof(b), "While: (%s)", cond);
          (yyval.pnode) = pt_node(b, (PTNode*)(yyvsp[0].pnode), NULL);
      }
#line 1582 "minicc.tab.c"
    break;

  case 40: /* $@6: %empty  */
#line 263 "minicc.y"
      {
          char *lcond = new_label();
          tac_emit_label(&taclist, lcond);
          push_label(lcond);
      }
#line 1592 "minicc.tab.c"
    break;

  case 41: /* $@7: %empty  */
#line 269 "minicc.y"
      {
          char *lbody = new_label();
          char *lend  = new_label();
          tac_emit_if_goto(&taclist, (yyvsp[-1].sval), lbody);
          tac_emit_goto   (&taclist, lend);
          tac_emit_label  (&taclist, lbody);
          push_label(lend);
          push_label((yyvsp[-1].sval));
      }
#line 1606 "minicc.tab.c"
    break;

  case 42: /* $@8: %empty  */
#line 279 "minicc.y"
      {
          char *cond  = pop_label();
          char *lend  = pop_label();
          char *lcond = pop_label();
          tac_emit_goto(&taclist, lcond);
          push_label(lend);
          push_label(cond);
          free(lcond);
      }
#line 1620 "minicc.tab.c"
    break;

  case 43: /* for_stmt: FOR LPAREN for_init SEMICOLON $@6 expr SEMICOLON $@7 for_update RPAREN $@8 block  */
#line 289 "minicc.y"
      {
          char *cond = pop_label();
          char *lend = pop_label();
          tac_emit_label(&taclist, lend);
          free(lend);
          char b[64]; snprintf(b, sizeof(b), "For: (%s)", cond);
          (yyval.pnode) = pt_node(b, (PTNode*)(yyvsp[0].pnode), NULL);
      }
#line 1633 "minicc.tab.c"
    break;

  case 44: /* for_init: decl_type ID ASSIGN expr  */
#line 301 "minicc.y"
      {
          if (sym_insert(&symtab, (yyvsp[-2].sval), (yyvsp[-3].sval), yyline) == -1) {
              fprintf(stderr, "Semantic Error (line %d): Variable '%s' already declared\n", yyline, (yyvsp[-2].sval));
              sem_errors++;
          } else {
              tac_emit_assign(&taclist, (yyvsp[-2].sval), (yyvsp[0].sval));
              Symbol *s = sym_lookup(&symtab, (yyvsp[-2].sval));
              if (s) s->is_initialized = 1;
          }
      }
#line 1648 "minicc.tab.c"
    break;

  case 45: /* for_init: ID ASSIGN expr  */
#line 312 "minicc.y"
      {
          Symbol *s = sym_lookup(&symtab, (yyvsp[-2].sval));
          if (!s) {
              fprintf(stderr, "Semantic Error (line %d): Undeclared variable '%s'\n", yyline, (yyvsp[-2].sval));
              sem_errors++;
          } else {
              tac_emit_assign(&taclist, (yyvsp[-2].sval), (yyvsp[0].sval)); s->is_initialized = 1;
          }
      }
#line 1662 "minicc.tab.c"
    break;

  case 47: /* for_update: ID ASSIGN expr  */
#line 326 "minicc.y"
      {
          Symbol *s = sym_lookup(&symtab, (yyvsp[-2].sval));
          if (!s) {
              fprintf(stderr, "Semantic Error (line %d): Undeclared variable '%s'\n", yyline, (yyvsp[-2].sval));
              sem_errors++;
          } else {
              tac_emit_assign(&taclist, (yyvsp[-2].sval), (yyvsp[0].sval));
          }
      }
#line 1676 "minicc.tab.c"
    break;

  case 49: /* $@9: %empty  */
#line 340 "minicc.y"
      { push_label("__BLOCK__"); pt_push(pt_leaf("__MARKER__")); }
#line 1682 "minicc.tab.c"
    break;

  case 50: /* block: LBRACE $@9 stmt_list RBRACE  */
#line 342 "minicc.y"
      {
          PTNode *blk = pt_leaf("Block");
          char *marker = pop_label();
          (void)marker;
          PTNode *collected[PT_STACK_SIZE];
          int n = 0;
          while (pt_top > 0) {
              PTNode *child = pt_pop();
              if (strcmp(child->label, "__MARKER__") == 0) { free(child); break; }
              collected[n++] = child;
          }
          for (int i = n-1; i >= 0; i--)
              if (blk->num_children < MAX_CHILDREN)
                  blk->children[blk->num_children++] = collected[i];
          (yyval.pnode) = blk;
      }
#line 1703 "minicc.tab.c"
    break;

  case 51: /* return_stmt: RETURN expr SEMICOLON  */
#line 362 "minicc.y"
      {
          tac_emit_return(&taclist, (yyvsp[-1].sval));
          char b[64]; snprintf(b, sizeof(b), "Return: %s", (yyvsp[-1].sval));
          (yyval.pnode) = pt_leaf(b);
      }
#line 1713 "minicc.tab.c"
    break;

  case 52: /* return_stmt: RETURN SEMICOLON  */
#line 368 "minicc.y"
      {
          tac_emit_return(&taclist, "");
          (yyval.pnode) = pt_leaf("Return");
      }
#line 1722 "minicc.tab.c"
    break;

  case 57: /* expr: expr PLUS expr  */
#line 379 "minicc.y"
                        { char *t=new_temp(); tac_emit_binary(&taclist,t,(yyvsp[-2].sval),"+",(yyvsp[0].sval)); (yyval.sval)=t; }
#line 1728 "minicc.tab.c"
    break;

  case 58: /* expr: expr MINUS expr  */
#line 380 "minicc.y"
                        { char *t=new_temp(); tac_emit_binary(&taclist,t,(yyvsp[-2].sval),"-",(yyvsp[0].sval)); (yyval.sval)=t; }
#line 1734 "minicc.tab.c"
    break;

  case 59: /* expr: expr TIMES expr  */
#line 381 "minicc.y"
                        { char *t=new_temp(); tac_emit_binary(&taclist,t,(yyvsp[-2].sval),"*",(yyvsp[0].sval)); (yyval.sval)=t; }
#line 1740 "minicc.tab.c"
    break;

  case 60: /* expr: expr DIVIDE expr  */
#line 382 "minicc.y"
                        { char *t=new_temp(); tac_emit_binary(&taclist,t,(yyvsp[-2].sval),"/",(yyvsp[0].sval)); (yyval.sval)=t; }
#line 1746 "minicc.tab.c"
    break;

  case 61: /* expr: expr EQ expr  */
#line 383 "minicc.y"
                        { char *t=new_temp(); tac_emit_binary(&taclist,t,(yyvsp[-2].sval),"==",(yyvsp[0].sval)); (yyval.sval)=t; }
#line 1752 "minicc.tab.c"
    break;

  case 62: /* expr: expr NEQ expr  */
#line 384 "minicc.y"
                        { char *t=new_temp(); tac_emit_binary(&taclist,t,(yyvsp[-2].sval),"!=",(yyvsp[0].sval)); (yyval.sval)=t; }
#line 1758 "minicc.tab.c"
    break;

  case 63: /* expr: expr LT expr  */
#line 385 "minicc.y"
                        { char *t=new_temp(); tac_emit_binary(&taclist,t,(yyvsp[-2].sval),"<",(yyvsp[0].sval)); (yyval.sval)=t; }
#line 1764 "minicc.tab.c"
    break;

  case 64: /* expr: expr GT expr  */
#line 386 "minicc.y"
                        { char *t=new_temp(); tac_emit_binary(&taclist,t,(yyvsp[-2].sval),">",(yyvsp[0].sval)); (yyval.sval)=t; }
#line 1770 "minicc.tab.c"
    break;

  case 65: /* expr: expr LEQ expr  */
#line 387 "minicc.y"
                        { char *t=new_temp(); tac_emit_binary(&taclist,t,(yyvsp[-2].sval),"<=",(yyvsp[0].sval)); (yyval.sval)=t; }
#line 1776 "minicc.tab.c"
    break;

  case 66: /* expr: expr GEQ expr  */
#line 388 "minicc.y"
                        { char *t=new_temp(); tac_emit_binary(&taclist,t,(yyvsp[-2].sval),">=",(yyvsp[0].sval)); (yyval.sval)=t; }
#line 1782 "minicc.tab.c"
    break;

  case 67: /* expr: expr AND expr  */
#line 389 "minicc.y"
                        { char *t=new_temp(); tac_emit_binary(&taclist,t,(yyvsp[-2].sval),"&&",(yyvsp[0].sval)); (yyval.sval)=t; }
#line 1788 "minicc.tab.c"
    break;

  case 68: /* expr: expr OR expr  */
#line 390 "minicc.y"
                        { char *t=new_temp(); tac_emit_binary(&taclist,t,(yyvsp[-2].sval),"||",(yyvsp[0].sval)); (yyval.sval)=t; }
#line 1794 "minicc.tab.c"
    break;

  case 69: /* expr: NOT expr  */
#line 391 "minicc.y"
                        { char *t=new_temp(); tac_emit_binary(&taclist,t,"!",(yyvsp[0].sval),""); (yyval.sval)=t; }
#line 1800 "minicc.tab.c"
    break;

  case 70: /* expr: MINUS expr  */
#line 393 "minicc.y"
                        { char *t=new_temp(); tac_emit_binary(&taclist,t,"-",(yyvsp[0].sval),""); (yyval.sval)=t; }
#line 1806 "minicc.tab.c"
    break;

  case 71: /* expr: LPAREN expr RPAREN  */
#line 394 "minicc.y"
                         { (yyval.sval) = (yyvsp[-1].sval); }
#line 1812 "minicc.tab.c"
    break;

  case 72: /* expr: ID  */
#line 396 "minicc.y"
      {
          if (!sym_lookup(&symtab, (yyvsp[0].sval))) {
              fprintf(stderr, "Semantic Error (line %d): Undeclared variable '%s'\n", yyline, (yyvsp[0].sval));
              sem_errors++;
          }
          (yyval.sval) = (yyvsp[0].sval);
      }
#line 1824 "minicc.tab.c"
    break;

  case 73: /* expr: INT_NUM  */
#line 403 "minicc.y"
                   { char *b=malloc(20); sprintf(b,"%d",(yyvsp[0].ival));         (yyval.sval)=b; }
#line 1830 "minicc.tab.c"
    break;

  case 74: /* expr: FLOAT_NUM  */
#line 404 "minicc.y"
                   { char *b=malloc(20); sprintf(b,"%.6f",(yyvsp[0].fval));       (yyval.sval)=b; }
#line 1836 "minicc.tab.c"
    break;

  case 75: /* expr: CHAR_LITERAL  */
#line 405 "minicc.y"
                   { char *b=malloc(8);  sprintf(b,"'%c'",(char)(yyvsp[0].ival)); (yyval.sval)=b; }
#line 1842 "minicc.tab.c"
    break;

  case 76: /* expr: STRING_LITERAL  */
#line 406 "minicc.y"
                     { (yyval.sval)=(yyvsp[0].sval); }
#line 1848 "minicc.tab.c"
    break;


#line 1852 "minicc.tab.c"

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

#line 409 "minicc.y"


static char *new_temp(void)  { char *b=malloc(16); tac_new_temp (&taclist,b); return b; }
static char *new_label(void) { char *b=malloc(16); tac_new_label(&taclist,b); return b; }

void yyerror(const char *s) {
    fprintf(stderr, "Syntax Error (line %d): %s\n", yyline, s);
}

int main(int argc, char *argv[]) {
    sym_init(&symtab);
    tac_init(&taclist);

    if (argc > 1) {
        extern FILE *yyin;
        yyin = fopen(argv[1], "r");
        if (!yyin) { perror("Cannot open file"); return 1; }
    }

    printf("=== Mini C Compiler — Complete (All Phases) ===\n");
    printf("Lexical + Syntax Analysis...\n");

    if (yyparse() != 0) { fprintf(stderr, "Parsing failed.\n"); return 1; }

    printf("Parsing successful!\n");
    if (sem_errors > 0)
        fprintf(stderr, "\n%d semantic error(s) found.\n", sem_errors);
    else
        printf("Semantic analysis passed — no errors.\n");

    /* 1. Parse Tree */
    pt_print(parse_tree_root);

    /* 2. Symbol Table */
    sym_print(&symtab);

    /* 3. Original TAC */
    printf("\n--- BEFORE OPTIMIZATION ---");
    tac_print(&taclist);

    /* 4. Optimize — make a copy first for comparison */
    TACList original = taclist;
    optimize(&taclist);

    /* 5. Optimization report */
    optimizer_print_comparison(&original, &taclist);

    /* 6. Optimized TAC */
    printf("--- AFTER OPTIMIZATION ---");
    tac_print(&taclist);

    /* 7. Target Code */
    codegen(&taclist);

    pt_free(parse_tree_root);
    return (sem_errors > 0) ? 2 : 0;
}
