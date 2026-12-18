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
#line 16 "parser.y"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

int yylex(void);
extern int yylineno;
void yyerror(const char *msg);

Node *ast_root = NULL;
int syntax_errors = 0;

static Node *make_binop(int op, Node *l, Node *r)
{
    Node *n = new_node(N_BINOP, yylineno);
    n->op = op;
    n->left = l;
    n->right = r;
    return n;
}

/* x += e, x -= e, x++ and x-- are all turned into  x = x op e  here,
   so the later phases only need to handle a normal assignment */
static Node *make_compound(Node *target, int op, Node *value)
{
    Node *n = new_node(N_ASSIGN, yylineno);
    n->left = target;
    n->right = make_binop(op, target, value);
    return n;
}

static Node *make_int(int v)
{
    Node *n = new_node(N_INT_LIT, yylineno);
    n->ival = v;
    return n;
}

#line 111 "parser.tab.c"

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

#include "parser.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_INT = 3,                        /* "int"  */
  YYSYMBOL_FLOAT = 4,                      /* "float"  */
  YYSYMBOL_VOID = 5,                       /* "void"  */
  YYSYMBOL_STRUCT = 6,                     /* "struct"  */
  YYSYMBOL_IF = 7,                         /* "if"  */
  YYSYMBOL_ELSE = 8,                       /* "else"  */
  YYSYMBOL_WHILE = 9,                      /* "while"  */
  YYSYMBOL_FOR = 10,                       /* "for"  */
  YYSYMBOL_RETURN = 11,                    /* "return"  */
  YYSYMBOL_BREAK = 12,                     /* "break"  */
  YYSYMBOL_CONTINUE = 13,                  /* "continue"  */
  YYSYMBOL_PRINTF = 14,                    /* "printf"  */
  YYSYMBOL_EQ = 15,                        /* "=="  */
  YYSYMBOL_NE = 16,                        /* "!="  */
  YYSYMBOL_LE = 17,                        /* "<="  */
  YYSYMBOL_GE = 18,                        /* ">="  */
  YYSYMBOL_AND = 19,                       /* "&&"  */
  YYSYMBOL_OR = 20,                        /* "||"  */
  YYSYMBOL_INC = 21,                       /* "++"  */
  YYSYMBOL_DEC = 22,                       /* "--"  */
  YYSYMBOL_ADD_ASSIGN = 23,                /* "+="  */
  YYSYMBOL_SUB_ASSIGN = 24,                /* "-="  */
  YYSYMBOL_ID = 25,                        /* "identifier"  */
  YYSYMBOL_INT_LIT = 26,                   /* "integer constant"  */
  YYSYMBOL_FLOAT_LIT = 27,                 /* "float constant"  */
  YYSYMBOL_STRING_LIT = 28,                /* "string"  */
  YYSYMBOL_29_ = 29,                       /* '='  */
  YYSYMBOL_30_ = 30,                       /* '<'  */
  YYSYMBOL_31_ = 31,                       /* '>'  */
  YYSYMBOL_32_ = 32,                       /* '+'  */
  YYSYMBOL_33_ = 33,                       /* '-'  */
  YYSYMBOL_34_ = 34,                       /* '*'  */
  YYSYMBOL_35_ = 35,                       /* '/'  */
  YYSYMBOL_36_ = 36,                       /* '%'  */
  YYSYMBOL_37_ = 37,                       /* '!'  */
  YYSYMBOL_UMINUS = 38,                    /* UMINUS  */
  YYSYMBOL_CAST = 39,                      /* CAST  */
  YYSYMBOL_LOWER_THAN_ELSE = 40,           /* LOWER_THAN_ELSE  */
  YYSYMBOL_41_ = 41,                       /* '{'  */
  YYSYMBOL_42_ = 42,                       /* '}'  */
  YYSYMBOL_43_ = 43,                       /* ';'  */
  YYSYMBOL_44_ = 44,                       /* ','  */
  YYSYMBOL_45_ = 45,                       /* '['  */
  YYSYMBOL_46_ = 46,                       /* ']'  */
  YYSYMBOL_47_ = 47,                       /* '('  */
  YYSYMBOL_48_ = 48,                       /* ')'  */
  YYSYMBOL_49_ = 49,                       /* '.'  */
  YYSYMBOL_YYACCEPT = 50,                  /* $accept  */
  YYSYMBOL_program = 51,                   /* program  */
  YYSYMBOL_ext_list = 52,                  /* ext_list  */
  YYSYMBOL_ext_def = 53,                   /* ext_def  */
  YYSYMBOL_struct_def = 54,                /* struct_def  */
  YYSYMBOL_member_list = 55,               /* member_list  */
  YYSYMBOL_member = 56,                    /* member  */
  YYSYMBOL_type_spec = 57,                 /* type_spec  */
  YYSYMBOL_var_decl = 58,                  /* var_decl  */
  YYSYMBOL_var_list = 59,                  /* var_list  */
  YYSYMBOL_var_item = 60,                  /* var_item  */
  YYSYMBOL_func_def = 61,                  /* func_def  */
  YYSYMBOL_param_opt = 62,                 /* param_opt  */
  YYSYMBOL_param_list = 63,                /* param_list  */
  YYSYMBOL_param = 64,                     /* param  */
  YYSYMBOL_block = 65,                     /* block  */
  YYSYMBOL_item_list = 66,                 /* item_list  */
  YYSYMBOL_item = 67,                      /* item  */
  YYSYMBOL_stmt = 68,                      /* stmt  */
  YYSYMBOL_printf_args = 69,               /* printf_args  */
  YYSYMBOL_opt_expr = 70,                  /* opt_expr  */
  YYSYMBOL_expr = 71,                      /* expr  */
  YYSYMBOL_lvalue = 72,                    /* lvalue  */
  YYSYMBOL_arg_opt = 73,                   /* arg_opt  */
  YYSYMBOL_arg_list = 74                   /* arg_list  */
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

#if 1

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
#endif /* 1 */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL \
             && defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
  YYLTYPE yyls_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE) \
             + YYSIZEOF (YYLTYPE)) \
      + 2 * YYSTACK_GAP_MAXIMUM)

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
#define YYFINAL  3
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   379

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  50
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  25
/* YYNRULES -- Number of rules.  */
#define YYNRULES  86
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  170

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   286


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
       2,     2,     2,    37,     2,     2,     2,    36,     2,     2,
      47,    48,    34,    32,    44,    33,    49,    35,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,    43,
      30,    29,    31,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    45,     2,    46,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    41,     2,    42,     2,     2,     2,     2,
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
      25,    26,    27,    28,    38,    39,    40
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,    98,    98,   104,   105,   109,   110,   111,   117,   124,
     125,   129,   135,   136,   137,   138,   146,   156,   157,   161,
     163,   170,   178,   187,   188,   189,   193,   194,   198,   206,
     211,   212,   216,   217,   221,   222,   224,   225,   229,   234,
     237,   243,   249,   251,   252,   253,   254,   258,   264,   265,
     269,   270,   276,   277,   278,   279,   280,   281,   282,   283,
     284,   285,   286,   287,   290,   293,   295,   297,   301,   302,
     303,   305,   306,   309,   312,   313,   314,   315,   316,   317,
     321,   323,   326,   332,   333,   337,   338
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if 1
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "\"int\"", "\"float\"",
  "\"void\"", "\"struct\"", "\"if\"", "\"else\"", "\"while\"", "\"for\"",
  "\"return\"", "\"break\"", "\"continue\"", "\"printf\"", "\"==\"",
  "\"!=\"", "\"<=\"", "\">=\"", "\"&&\"", "\"||\"", "\"++\"", "\"--\"",
  "\"+=\"", "\"-=\"", "\"identifier\"", "\"integer constant\"",
  "\"float constant\"", "\"string\"", "'='", "'<'", "'>'", "'+'", "'-'",
  "'*'", "'/'", "'%'", "'!'", "UMINUS", "CAST", "LOWER_THAN_ELSE", "'{'",
  "'}'", "';'", "','", "'['", "']'", "'('", "')'", "'.'", "$accept",
  "program", "ext_list", "ext_def", "struct_def", "member_list", "member",
  "type_spec", "var_decl", "var_list", "var_item", "func_def", "param_opt",
  "param_list", "param", "block", "item_list", "item", "stmt",
  "printf_args", "opt_expr", "expr", "lvalue", "arg_opt", "arg_list", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-135)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-25)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
    -135,    10,    99,  -135,  -135,  -135,  -135,     0,  -135,  -135,
       6,  -135,  -135,    -4,    26,    39,  -135,   194,   278,    13,
     212,  -135,    29,    47,    -2,  -135,    75,    88,    88,   -17,
    -135,  -135,   278,   278,   148,   301,   142,    73,    72,    96,
      76,    79,  -135,    -9,  -135,  -135,    91,  -135,    92,   -27,
    -135,  -135,   278,   278,   115,  -135,  -135,    93,   171,   278,
     278,   278,   278,   278,   278,   278,   278,   278,   278,   278,
     278,   278,  -135,  -135,   278,   278,   278,  -135,  -135,   109,
     194,  -135,  -135,   237,   301,   107,   114,  -135,   278,  -135,
     322,   322,    33,    33,   333,   311,    33,    33,    95,    95,
    -135,  -135,  -135,   301,   301,   301,  -135,  -135,  -135,  -135,
    -135,   278,  -135,    85,   301,   116,   120,   130,   132,   -14,
     137,   140,   145,  -135,  -135,    29,  -135,  -135,  -135,  -135,
      44,  -135,   278,   278,   148,  -135,   259,  -135,  -135,   156,
    -135,   193,   215,   278,   150,   301,  -135,  -135,   135,   135,
     151,   278,    37,   188,  -135,   278,   177,   278,   178,   135,
     166,   278,   301,  -135,  -135,   135,   174,  -135,   135,  -135
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       3,     0,     2,     1,    12,    13,    14,     0,     4,     5,
       0,     6,     7,    15,    19,     0,    17,     0,     0,     0,
      23,    16,     0,     0,     0,     9,     0,     0,     0,    80,
      69,    70,     0,     0,     0,    21,    71,     0,    14,     0,
       0,    25,    26,    19,    18,    15,     0,    10,     0,    80,
      78,    79,     0,    83,     0,    66,    65,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    76,    77,     0,     0,     0,    20,    28,     0,
       0,     8,    11,     0,    85,     0,    84,    82,     0,    68,
      61,    62,    59,    60,    63,    64,    57,    58,    52,    53,
      54,    55,    56,    74,    75,    73,    30,    22,    27,    81,
      72,     0,    67,     0,    86,     0,     0,     0,     0,     0,
       0,     0,     0,    29,    36,     0,    32,    34,    31,    33,
       0,    47,     0,     0,    50,    43,     0,    44,    45,     0,
      35,     0,     0,    50,     0,    51,    42,    48,     0,     0,
       0,    50,     0,    37,    39,    50,     0,     0,     0,     0,
       0,    50,    49,    46,    38,     0,     0,    41,     0,    40
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -135,  -135,  -135,  -135,  -135,  -135,   213,     4,  -108,  -135,
     214,  -135,  -135,  -135,   158,   160,  -135,  -135,   211,  -135,
    -134,   -18,    81,  -135,  -135
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_uint8 yydefgoto[] =
{
       0,     1,     2,     8,     9,    24,    25,    26,    11,    15,
      16,    12,    40,    41,    42,   127,   113,   128,   129,   152,
     144,   130,    36,    85,    86
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      35,     4,     5,     6,    23,   126,    10,    27,    28,   150,
       3,    29,    30,    31,    55,    56,    58,   156,    52,    32,
      18,   160,    54,    33,    39,    13,   143,   166,    52,   135,
      53,    14,    54,    34,    83,    84,    19,    17,    57,    37,
      46,    90,    91,    92,    93,    94,    95,    96,    97,    98,
      99,   100,   101,   102,    43,    18,   103,   104,   105,    59,
      60,    61,    62,    63,    64,    67,    68,    69,    70,    71,
     112,    19,    45,    20,    65,    66,    67,    68,    69,    70,
      71,   157,    21,    22,    39,   158,   115,   140,     4,     5,
       6,    23,   116,   114,   117,   118,   119,   120,   121,   122,
      48,   136,     4,     5,     6,     7,    27,    28,    50,    51,
      29,    30,    31,    49,   141,   142,   145,   125,    32,    77,
     -24,    78,    33,    80,    79,   145,   106,   123,   124,    69,
      70,    71,    34,   145,    81,    82,   115,   145,   125,   162,
      87,    88,   116,   145,   117,   118,   119,   120,   121,   122,
     106,     4,     5,     6,    23,   110,    27,    28,   111,   131,
      29,    30,    31,    72,    73,    74,    75,   132,    32,    27,
      28,    76,    33,    29,    30,    31,   106,   133,   124,   134,
     137,    32,    34,   138,   147,    33,    59,    60,    61,    62,
      63,    64,   139,   151,   155,    34,   159,     4,     5,     6,
      23,    65,    66,    67,    68,    69,    70,    71,    59,    60,
      61,    62,    63,    64,   165,     4,     5,    38,    23,    89,
     161,   163,   168,    65,    66,    67,    68,    69,    70,    71,
      59,    60,    61,    62,    63,    64,    44,    47,   108,   107,
       0,   148,     0,     0,     0,    65,    66,    67,    68,    69,
      70,    71,    59,    60,    61,    62,    63,    64,     0,     0,
       0,     0,     0,   149,     0,     0,     0,    65,    66,    67,
      68,    69,    70,    71,    59,    60,    61,    62,    63,    64,
       0,     0,     0,   109,     0,     0,     0,     0,     0,    65,
      66,    67,    68,    69,    70,    71,     0,     0,     0,    27,
      28,     0,   146,    29,    30,    31,     0,     0,     0,     0,
       0,    32,     0,     0,     0,    33,    59,    60,    61,    62,
      63,    64,     0,     0,     0,    34,    59,    60,    61,    62,
      63,    65,    66,    67,    68,    69,    70,    71,     0,    61,
      62,    65,    66,    67,    68,    69,    70,    71,    59,    60,
      61,    62,    65,    66,    67,    68,    69,    70,    71,   153,
     154,     0,     0,    65,    66,    67,    68,    69,    70,    71,
     164,     0,     0,     0,     0,     0,   167,     0,     0,   169
};

static const yytype_int16 yycheck[] =
{
      18,     3,     4,     5,     6,   113,     2,    21,    22,   143,
       0,    25,    26,    27,    32,    33,    34,   151,    45,    33,
      29,   155,    49,    37,    20,    25,   134,   161,    45,    43,
      47,    25,    49,    47,    52,    53,    45,    41,    34,    26,
      42,    59,    60,    61,    62,    63,    64,    65,    66,    67,
      68,    69,    70,    71,    25,    29,    74,    75,    76,    15,
      16,    17,    18,    19,    20,    32,    33,    34,    35,    36,
      88,    45,    25,    47,    30,    31,    32,    33,    34,    35,
      36,    44,    43,    44,    80,    48,     1,    43,     3,     4,
       5,     6,     7,   111,     9,    10,    11,    12,    13,    14,
      25,   119,     3,     4,     5,     6,    21,    22,    27,    28,
      25,    26,    27,    25,   132,   133,   134,   113,    33,    46,
      48,    25,    37,    44,    48,   143,    41,    42,    43,    34,
      35,    36,    47,   151,    43,    43,     1,   155,   134,   157,
      25,    48,     7,   161,     9,    10,    11,    12,    13,    14,
      41,     3,     4,     5,     6,    48,    21,    22,    44,    43,
      25,    26,    27,    21,    22,    23,    24,    47,    33,    21,
      22,    29,    37,    25,    26,    27,    41,    47,    43,    47,
      43,    33,    47,    43,    28,    37,    15,    16,    17,    18,
      19,    20,    47,    43,    43,    47,     8,     3,     4,     5,
       6,    30,    31,    32,    33,    34,    35,    36,    15,    16,
      17,    18,    19,    20,    48,     3,     4,     5,     6,    48,
      43,    43,    48,    30,    31,    32,    33,    34,    35,    36,
      15,    16,    17,    18,    19,    20,    22,    24,    80,    79,
      -1,    48,    -1,    -1,    -1,    30,    31,    32,    33,    34,
      35,    36,    15,    16,    17,    18,    19,    20,    -1,    -1,
      -1,    -1,    -1,    48,    -1,    -1,    -1,    30,    31,    32,
      33,    34,    35,    36,    15,    16,    17,    18,    19,    20,
      -1,    -1,    -1,    46,    -1,    -1,    -1,    -1,    -1,    30,
      31,    32,    33,    34,    35,    36,    -1,    -1,    -1,    21,
      22,    -1,    43,    25,    26,    27,    -1,    -1,    -1,    -1,
      -1,    33,    -1,    -1,    -1,    37,    15,    16,    17,    18,
      19,    20,    -1,    -1,    -1,    47,    15,    16,    17,    18,
      19,    30,    31,    32,    33,    34,    35,    36,    -1,    17,
      18,    30,    31,    32,    33,    34,    35,    36,    15,    16,
      17,    18,    30,    31,    32,    33,    34,    35,    36,   148,
     149,    -1,    -1,    30,    31,    32,    33,    34,    35,    36,
     159,    -1,    -1,    -1,    -1,    -1,   165,    -1,    -1,   168
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,    51,    52,     0,     3,     4,     5,     6,    53,    54,
      57,    58,    61,    25,    25,    59,    60,    41,    29,    45,
      47,    43,    44,     6,    55,    56,    57,    21,    22,    25,
      26,    27,    33,    37,    47,    71,    72,    26,     5,    57,
      62,    63,    64,    25,    60,    25,    42,    56,    25,    25,
      72,    72,    45,    47,    49,    71,    71,    57,    71,    15,
      16,    17,    18,    19,    20,    30,    31,    32,    33,    34,
      35,    36,    21,    22,    23,    24,    29,    46,    25,    48,
      44,    43,    43,    71,    71,    73,    74,    25,    48,    48,
      71,    71,    71,    71,    71,    71,    71,    71,    71,    71,
      71,    71,    71,    71,    71,    71,    41,    65,    64,    46,
      48,    44,    71,    66,    71,     1,     7,     9,    10,    11,
      12,    13,    14,    42,    43,    57,    58,    65,    67,    68,
      71,    43,    47,    47,    47,    43,    71,    43,    43,    47,
      43,    71,    71,    58,    70,    71,    43,    28,    48,    48,
      70,    43,    69,    68,    68,    43,    70,    44,    48,     8,
      70,    43,    71,    43,    68,    48,    70,    68,    48,    68
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    50,    51,    52,    52,    53,    53,    53,    54,    55,
      55,    56,    57,    57,    57,    57,    58,    59,    59,    60,
      60,    60,    61,    62,    62,    62,    63,    63,    64,    65,
      66,    66,    67,    67,    68,    68,    68,    68,    68,    68,
      68,    68,    68,    68,    68,    68,    68,    68,    69,    69,
      70,    70,    71,    71,    71,    71,    71,    71,    71,    71,
      71,    71,    71,    71,    71,    71,    71,    71,    71,    71,
      71,    71,    71,    71,    71,    71,    71,    71,    71,    71,
      72,    72,    72,    73,    73,    74,    74
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     0,     2,     1,     1,     1,     6,     1,
       2,     3,     1,     1,     1,     2,     3,     1,     3,     1,
       4,     3,     6,     0,     1,     1,     1,     3,     2,     3,
       0,     2,     1,     1,     1,     2,     1,     5,     7,     5,
       9,     8,     3,     2,     2,     2,     6,     2,     0,     3,
       0,     1,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     2,     2,     4,     3,     1,
       1,     1,     4,     3,     3,     3,     2,     2,     2,     2,
       1,     4,     3,     0,     1,     1,     3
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

/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)                                \
    do                                                                  \
      if (N)                                                            \
        {                                                               \
          (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;        \
          (Current).first_column = YYRHSLOC (Rhs, 1).first_column;      \
          (Current).last_line    = YYRHSLOC (Rhs, N).last_line;         \
          (Current).last_column  = YYRHSLOC (Rhs, N).last_column;       \
        }                                                               \
      else                                                              \
        {                                                               \
          (Current).first_line   = (Current).last_line   =              \
            YYRHSLOC (Rhs, 0).last_line;                                \
          (Current).first_column = (Current).last_column =              \
            YYRHSLOC (Rhs, 0).last_column;                              \
        }                                                               \
    while (0)
#endif

#define YYRHSLOC(Rhs, K) ((Rhs)[K])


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


/* YYLOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

# ifndef YYLOCATION_PRINT

#  if defined YY_LOCATION_PRINT

   /* Temporary convenience wrapper in case some people defined the
      undocumented and private YY_LOCATION_PRINT macros.  */
#   define YYLOCATION_PRINT(File, Loc)  YY_LOCATION_PRINT(File, *(Loc))

#  elif defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL

/* Print *YYLOCP on YYO.  Private, do not rely on its existence. */

YY_ATTRIBUTE_UNUSED
static int
yy_location_print_ (FILE *yyo, YYLTYPE const * const yylocp)
{
  int res = 0;
  int end_col = 0 != yylocp->last_column ? yylocp->last_column - 1 : 0;
  if (0 <= yylocp->first_line)
    {
      res += YYFPRINTF (yyo, "%d", yylocp->first_line);
      if (0 <= yylocp->first_column)
        res += YYFPRINTF (yyo, ".%d", yylocp->first_column);
    }
  if (0 <= yylocp->last_line)
    {
      if (yylocp->first_line < yylocp->last_line)
        {
          res += YYFPRINTF (yyo, "-%d", yylocp->last_line);
          if (0 <= end_col)
            res += YYFPRINTF (yyo, ".%d", end_col);
        }
      else if (0 <= end_col && yylocp->first_column < end_col)
        res += YYFPRINTF (yyo, "-%d", end_col);
    }
  return res;
}

#   define YYLOCATION_PRINT  yy_location_print_

    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT(File, Loc)  YYLOCATION_PRINT(File, &(Loc))

#  else

#   define YYLOCATION_PRINT(File, Loc) ((void) 0)
    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT  YYLOCATION_PRINT

#  endif
# endif /* !defined YYLOCATION_PRINT */


# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value, Location); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  YY_USE (yylocationp);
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
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  YYLOCATION_PRINT (yyo, yylocationp);
  YYFPRINTF (yyo, ": ");
  yy_symbol_value_print (yyo, yykind, yyvaluep, yylocationp);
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
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp, YYLTYPE *yylsp,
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
                       &yyvsp[(yyi + 1) - (yynrhs)],
                       &(yylsp[(yyi + 1) - (yynrhs)]));
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, yylsp, Rule); \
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


/* Context of a parse error.  */
typedef struct
{
  yy_state_t *yyssp;
  yysymbol_kind_t yytoken;
  YYLTYPE *yylloc;
} yypcontext_t;

/* Put in YYARG at most YYARGN of the expected tokens given the
   current YYCTX, and return the number of tokens stored in YYARG.  If
   YYARG is null, return the number of expected tokens (guaranteed to
   be less than YYNTOKENS).  Return YYENOMEM on memory exhaustion.
   Return 0 if there are more than YYARGN expected tokens, yet fill
   YYARG up to YYARGN. */
static int
yypcontext_expected_tokens (const yypcontext_t *yyctx,
                            yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  int yyn = yypact[+*yyctx->yyssp];
  if (!yypact_value_is_default (yyn))
    {
      /* Start YYX at -YYN if negative to avoid negative indexes in
         YYCHECK.  In other words, skip the first -YYN actions for
         this state because they are default actions.  */
      int yyxbegin = yyn < 0 ? -yyn : 0;
      /* Stay within bounds of both yycheck and yytname.  */
      int yychecklim = YYLAST - yyn + 1;
      int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
      int yyx;
      for (yyx = yyxbegin; yyx < yyxend; ++yyx)
        if (yycheck[yyx + yyn] == yyx && yyx != YYSYMBOL_YYerror
            && !yytable_value_is_error (yytable[yyx + yyn]))
          {
            if (!yyarg)
              ++yycount;
            else if (yycount == yyargn)
              return 0;
            else
              yyarg[yycount++] = YY_CAST (yysymbol_kind_t, yyx);
          }
    }
  if (yyarg && yycount == 0 && 0 < yyargn)
    yyarg[0] = YYSYMBOL_YYEMPTY;
  return yycount;
}




#ifndef yystrlen
# if defined __GLIBC__ && defined _STRING_H
#  define yystrlen(S) (YY_CAST (YYPTRDIFF_T, strlen (S)))
# else
/* Return the length of YYSTR.  */
static YYPTRDIFF_T
yystrlen (const char *yystr)
{
  YYPTRDIFF_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
# endif
#endif

#ifndef yystpcpy
# if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#  define yystpcpy stpcpy
# else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
static char *
yystpcpy (char *yydest, const char *yysrc)
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
# endif
#endif

#ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYPTRDIFF_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYPTRDIFF_T yyn = 0;
      char const *yyp = yystr;
      for (;;)
        switch (*++yyp)
          {
          case '\'':
          case ',':
            goto do_not_strip_quotes;

          case '\\':
            if (*++yyp != '\\')
              goto do_not_strip_quotes;
            else
              goto append;

          append:
          default:
            if (yyres)
              yyres[yyn] = *yyp;
            yyn++;
            break;

          case '"':
            if (yyres)
              yyres[yyn] = '\0';
            return yyn;
          }
    do_not_strip_quotes: ;
    }

  if (yyres)
    return yystpcpy (yyres, yystr) - yyres;
  else
    return yystrlen (yystr);
}
#endif


static int
yy_syntax_error_arguments (const yypcontext_t *yyctx,
                           yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  /* There are many possibilities here to consider:
     - If this state is a consistent state with a default action, then
       the only way this function was invoked is if the default action
       is an error action.  In that case, don't check for expected
       tokens because there are none.
     - The only way there can be no lookahead present (in yychar) is if
       this state is a consistent state with a default action.  Thus,
       detecting the absence of a lookahead is sufficient to determine
       that there is no unexpected or expected token to report.  In that
       case, just report a simple "syntax error".
     - Don't assume there isn't a lookahead just because this state is a
       consistent state with a default action.  There might have been a
       previous inconsistent state, consistent state with a non-default
       action, or user semantic action that manipulated yychar.
     - Of course, the expected token list depends on states to have
       correct lookahead information, and it depends on the parser not
       to perform extra reductions after fetching a lookahead from the
       scanner and before detecting a syntax error.  Thus, state merging
       (from LALR or IELR) and default reductions corrupt the expected
       token list.  However, the list is correct for canonical LR with
       one exception: it will still contain any token that will not be
       accepted due to an error action in a later state.
  */
  if (yyctx->yytoken != YYSYMBOL_YYEMPTY)
    {
      int yyn;
      if (yyarg)
        yyarg[yycount] = yyctx->yytoken;
      ++yycount;
      yyn = yypcontext_expected_tokens (yyctx,
                                        yyarg ? yyarg + 1 : yyarg, yyargn - 1);
      if (yyn == YYENOMEM)
        return YYENOMEM;
      else
        yycount += yyn;
    }
  return yycount;
}

/* Copy into *YYMSG, which is of size *YYMSG_ALLOC, an error message
   about the unexpected token YYTOKEN for the state stack whose top is
   YYSSP.

   Return 0 if *YYMSG was successfully written.  Return -1 if *YYMSG is
   not large enough to hold the message.  In that case, also set
   *YYMSG_ALLOC to the required number of bytes.  Return YYENOMEM if the
   required number of bytes is too large to store.  */
static int
yysyntax_error (YYPTRDIFF_T *yymsg_alloc, char **yymsg,
                const yypcontext_t *yyctx)
{
  enum { YYARGS_MAX = 5 };
  /* Internationalized format string. */
  const char *yyformat = YY_NULLPTR;
  /* Arguments of yyformat: reported tokens (one for the "unexpected",
     one per "expected"). */
  yysymbol_kind_t yyarg[YYARGS_MAX];
  /* Cumulated lengths of YYARG.  */
  YYPTRDIFF_T yysize = 0;

  /* Actual size of YYARG. */
  int yycount = yy_syntax_error_arguments (yyctx, yyarg, YYARGS_MAX);
  if (yycount == YYENOMEM)
    return YYENOMEM;

  switch (yycount)
    {
#define YYCASE_(N, S)                       \
      case N:                               \
        yyformat = S;                       \
        break
    default: /* Avoid compiler warnings. */
      YYCASE_(0, YY_("syntax error"));
      YYCASE_(1, YY_("syntax error, unexpected %s"));
      YYCASE_(2, YY_("syntax error, unexpected %s, expecting %s"));
      YYCASE_(3, YY_("syntax error, unexpected %s, expecting %s or %s"));
      YYCASE_(4, YY_("syntax error, unexpected %s, expecting %s or %s or %s"));
      YYCASE_(5, YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s"));
#undef YYCASE_
    }

  /* Compute error message size.  Don't count the "%s"s, but reserve
     room for the terminator.  */
  yysize = yystrlen (yyformat) - 2 * yycount + 1;
  {
    int yyi;
    for (yyi = 0; yyi < yycount; ++yyi)
      {
        YYPTRDIFF_T yysize1
          = yysize + yytnamerr (YY_NULLPTR, yytname[yyarg[yyi]]);
        if (yysize <= yysize1 && yysize1 <= YYSTACK_ALLOC_MAXIMUM)
          yysize = yysize1;
        else
          return YYENOMEM;
      }
  }

  if (*yymsg_alloc < yysize)
    {
      *yymsg_alloc = 2 * yysize;
      if (! (yysize <= *yymsg_alloc
             && *yymsg_alloc <= YYSTACK_ALLOC_MAXIMUM))
        *yymsg_alloc = YYSTACK_ALLOC_MAXIMUM;
      return -1;
    }

  /* Avoid sprintf, as that infringes on the user's name space.
     Don't have undefined behavior even if the translation
     produced a string with the wrong number of "%s"s.  */
  {
    char *yyp = *yymsg;
    int yyi = 0;
    while ((*yyp = *yyformat) != '\0')
      if (*yyp == '%' && yyformat[1] == 's' && yyi < yycount)
        {
          yyp += yytnamerr (yyp, yytname[yyarg[yyi++]]);
          yyformat += 2;
        }
      else
        {
          ++yyp;
          ++yyformat;
        }
  }
  return 0;
}


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep, YYLTYPE *yylocationp)
{
  YY_USE (yyvaluep);
  YY_USE (yylocationp);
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
/* Location data for the lookahead symbol.  */
YYLTYPE yylloc
# if defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL
  = { 1, 1, 1, 1 }
# endif
;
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

    /* The location stack: array, bottom, top.  */
    YYLTYPE yylsa[YYINITDEPTH];
    YYLTYPE *yyls = yylsa;
    YYLTYPE *yylsp = yyls;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;
  YYLTYPE yyloc;

  /* The locations where the error started and ended.  */
  YYLTYPE yyerror_range[3];

  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYPTRDIFF_T yymsg_alloc = sizeof yymsgbuf;

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N), yylsp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  yylsp[0] = yylloc;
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
        YYLTYPE *yyls1 = yyls;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yyls1, yysize * YYSIZEOF (*yylsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
        yyls = yyls1;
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
        YYSTACK_RELOCATE (yyls_alloc, yyls);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;
      yylsp = yyls + yysize - 1;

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
      yyerror_range[1] = yylloc;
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
  *++yylsp = yylloc;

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

  /* Default location. */
  YYLLOC_DEFAULT (yyloc, (yylsp - yylen), yylen);
  yyerror_range[1] = yyloc;
  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* program: ext_list  */
#line 98 "parser.y"
                                    { ast_root = new_node(N_PROGRAM, 1);
                                      ast_root->list = (yyvsp[0].node);
                                      (yyval.node) = ast_root; }
#line 1710 "parser.tab.c"
    break;

  case 3: /* ext_list: %empty  */
#line 104 "parser.y"
                                    { (yyval.node) = NULL; }
#line 1716 "parser.tab.c"
    break;

  case 4: /* ext_list: ext_list ext_def  */
#line 105 "parser.y"
                                    { (yyval.node) = append_node((yyvsp[-1].node), (yyvsp[0].node)); }
#line 1722 "parser.tab.c"
    break;

  case 5: /* ext_def: struct_def  */
#line 109 "parser.y"
                                    { (yyval.node) = (yyvsp[0].node); }
#line 1728 "parser.tab.c"
    break;

  case 6: /* ext_def: var_decl  */
#line 110 "parser.y"
                                    { (yyval.node) = (yyvsp[0].node); }
#line 1734 "parser.tab.c"
    break;

  case 7: /* ext_def: func_def  */
#line 111 "parser.y"
                                    { (yyval.node) = (yyvsp[0].node); }
#line 1740 "parser.tab.c"
    break;

  case 8: /* struct_def: "struct" "identifier" '{' member_list '}' ';'  */
#line 118 "parser.y"
                                    { (yyval.node) = new_node(N_STRUCT_DEF, (yylsp[-4]).first_line);
                                      (yyval.node)->name = (yyvsp[-4].sval);
                                      (yyval.node)->list = (yyvsp[-2].node); }
#line 1748 "parser.tab.c"
    break;

  case 9: /* member_list: member  */
#line 124 "parser.y"
                                    { (yyval.node) = (yyvsp[0].node); }
#line 1754 "parser.tab.c"
    break;

  case 10: /* member_list: member_list member  */
#line 125 "parser.y"
                                    { (yyval.node) = append_node((yyvsp[-1].node), (yyvsp[0].node)); }
#line 1760 "parser.tab.c"
    break;

  case 11: /* member: type_spec "identifier" ';'  */
#line 129 "parser.y"
                                    { (yyval.node) = new_node(N_VAR_DECL, yylineno);
                                      (yyval.node)->name = (yyvsp[-1].sval);
                                      (yyval.node)->vtype = (yyvsp[-2].type); }
#line 1768 "parser.tab.c"
    break;

  case 12: /* type_spec: "int"  */
#line 135 "parser.y"
                                    { (yyval.type) = make_type(TY_INT, NULL, 0); }
#line 1774 "parser.tab.c"
    break;

  case 13: /* type_spec: "float"  */
#line 136 "parser.y"
                                    { (yyval.type) = make_type(TY_FLOAT, NULL, 0); }
#line 1780 "parser.tab.c"
    break;

  case 14: /* type_spec: "void"  */
#line 137 "parser.y"
                                    { (yyval.type) = make_type(TY_VOID, NULL, 0); }
#line 1786 "parser.tab.c"
    break;

  case 15: /* type_spec: "struct" "identifier"  */
#line 138 "parser.y"
                                    { (yyval.type) = make_type(TY_STRUCT, (yyvsp[0].sval), 0); }
#line 1792 "parser.tab.c"
    break;

  case 16: /* var_decl: type_spec var_list ';'  */
#line 146 "parser.y"
                                    { Node *p;
                                      for (p = (yyvsp[-1].node); p; p = p->next) {
                                          int size = p->vtype.size;
                                          p->vtype = (yyvsp[-2].type);
                                          p->vtype.size = size;
                                      }
                                      (yyval.node) = (yyvsp[-1].node); }
#line 1804 "parser.tab.c"
    break;

  case 17: /* var_list: var_item  */
#line 156 "parser.y"
                                    { (yyval.node) = (yyvsp[0].node); }
#line 1810 "parser.tab.c"
    break;

  case 18: /* var_list: var_list ',' var_item  */
#line 157 "parser.y"
                                    { (yyval.node) = append_node((yyvsp[-2].node), (yyvsp[0].node)); }
#line 1816 "parser.tab.c"
    break;

  case 19: /* var_item: "identifier"  */
#line 161 "parser.y"
                                    { (yyval.node) = new_node(N_VAR_DECL, yylineno);
                                      (yyval.node)->name = (yyvsp[0].sval); }
#line 1823 "parser.tab.c"
    break;

  case 20: /* var_item: "identifier" '[' "integer constant" ']'  */
#line 163 "parser.y"
                                    { (yyval.node) = new_node(N_VAR_DECL, yylineno);
                                      (yyval.node)->name = (yyvsp[-3].sval);
                                      (yyval.node)->vtype.size = (yyvsp[-1].ival);
                                      if ((yyvsp[-1].ival) <= 0) {
                                          printf("Syntax error (line %d): array size must be greater than 0\n", yylineno);
                                          syntax_errors++;
                                      } }
#line 1835 "parser.tab.c"
    break;

  case 21: /* var_item: "identifier" '=' expr  */
#line 170 "parser.y"
                                    { (yyval.node) = new_node(N_VAR_DECL, yylineno);
                                      (yyval.node)->name = (yyvsp[-2].sval);
                                      (yyval.node)->left = (yyvsp[0].node); }
#line 1843 "parser.tab.c"
    break;

  case 22: /* func_def: type_spec "identifier" '(' param_opt ')' block  */
#line 179 "parser.y"
                                    { (yyval.node) = new_node(N_FUNC_DEF, (yylsp[-4]).first_line);
                                      (yyval.node)->vtype = (yyvsp[-5].type);
                                      (yyval.node)->name = (yyvsp[-4].sval);
                                      (yyval.node)->list = (yyvsp[-2].node);
                                      (yyval.node)->body = (yyvsp[0].node); }
#line 1853 "parser.tab.c"
    break;

  case 23: /* param_opt: %empty  */
#line 187 "parser.y"
                                    { (yyval.node) = NULL; }
#line 1859 "parser.tab.c"
    break;

  case 24: /* param_opt: "void"  */
#line 188 "parser.y"
                                    { (yyval.node) = NULL; }
#line 1865 "parser.tab.c"
    break;

  case 25: /* param_opt: param_list  */
#line 189 "parser.y"
                                    { (yyval.node) = (yyvsp[0].node); }
#line 1871 "parser.tab.c"
    break;

  case 26: /* param_list: param  */
#line 193 "parser.y"
                                    { (yyval.node) = (yyvsp[0].node); }
#line 1877 "parser.tab.c"
    break;

  case 27: /* param_list: param_list ',' param  */
#line 194 "parser.y"
                                    { (yyval.node) = append_node((yyvsp[-2].node), (yyvsp[0].node)); }
#line 1883 "parser.tab.c"
    break;

  case 28: /* param: type_spec "identifier"  */
#line 198 "parser.y"
                                    { (yyval.node) = new_node(N_PARAM, yylineno);
                                      (yyval.node)->vtype = (yyvsp[-1].type);
                                      (yyval.node)->name = (yyvsp[0].sval); }
#line 1891 "parser.tab.c"
    break;

  case 29: /* block: '{' item_list '}'  */
#line 206 "parser.y"
                                    { (yyval.node) = new_node(N_BLOCK, yylineno);
                                      (yyval.node)->list = (yyvsp[-1].node); }
#line 1898 "parser.tab.c"
    break;

  case 30: /* item_list: %empty  */
#line 211 "parser.y"
                                    { (yyval.node) = NULL; }
#line 1904 "parser.tab.c"
    break;

  case 31: /* item_list: item_list item  */
#line 212 "parser.y"
                                    { (yyval.node) = append_node((yyvsp[-1].node), (yyvsp[0].node)); }
#line 1910 "parser.tab.c"
    break;

  case 32: /* item: var_decl  */
#line 216 "parser.y"
                                    { (yyval.node) = (yyvsp[0].node); }
#line 1916 "parser.tab.c"
    break;

  case 33: /* item: stmt  */
#line 217 "parser.y"
                                    { (yyval.node) = (yyvsp[0].node); }
#line 1922 "parser.tab.c"
    break;

  case 34: /* stmt: block  */
#line 221 "parser.y"
                                    { (yyval.node) = (yyvsp[0].node); }
#line 1928 "parser.tab.c"
    break;

  case 35: /* stmt: expr ';'  */
#line 222 "parser.y"
                                    { (yyval.node) = new_node(N_EXPR_STMT, yylineno);
                                      (yyval.node)->left = (yyvsp[-1].node); }
#line 1935 "parser.tab.c"
    break;

  case 36: /* stmt: ';'  */
#line 224 "parser.y"
                                    { (yyval.node) = new_node(N_EMPTY, yylineno); }
#line 1941 "parser.tab.c"
    break;

  case 37: /* stmt: "if" '(' expr ')' stmt  */
#line 226 "parser.y"
                                    { (yyval.node) = new_node(N_IF, yylineno);
                                      (yyval.node)->cond = (yyvsp[-2].node);
                                      (yyval.node)->body = (yyvsp[0].node); }
#line 1949 "parser.tab.c"
    break;

  case 38: /* stmt: "if" '(' expr ')' stmt "else" stmt  */
#line 230 "parser.y"
                                    { (yyval.node) = new_node(N_IF, yylineno);
                                      (yyval.node)->cond = (yyvsp[-4].node);
                                      (yyval.node)->body = (yyvsp[-2].node);
                                      (yyval.node)->else_body = (yyvsp[0].node); }
#line 1958 "parser.tab.c"
    break;

  case 39: /* stmt: "while" '(' expr ')' stmt  */
#line 234 "parser.y"
                                    { (yyval.node) = new_node(N_WHILE, yylineno);
                                      (yyval.node)->cond = (yyvsp[-2].node);
                                      (yyval.node)->body = (yyvsp[0].node); }
#line 1966 "parser.tab.c"
    break;

  case 40: /* stmt: "for" '(' opt_expr ';' opt_expr ';' opt_expr ')' stmt  */
#line 238 "parser.y"
                                    { (yyval.node) = new_node(N_FOR, yylineno);
                                      (yyval.node)->init = (yyvsp[-6].node);
                                      (yyval.node)->cond = (yyvsp[-4].node);
                                      (yyval.node)->update = (yyvsp[-2].node);
                                      (yyval.node)->body = (yyvsp[0].node); }
#line 1976 "parser.tab.c"
    break;

  case 41: /* stmt: "for" '(' var_decl opt_expr ';' opt_expr ')' stmt  */
#line 244 "parser.y"
                                    { (yyval.node) = new_node(N_FOR, yylineno);
                                      (yyval.node)->init = (yyvsp[-5].node);
                                      (yyval.node)->cond = (yyvsp[-4].node);
                                      (yyval.node)->update = (yyvsp[-2].node);
                                      (yyval.node)->body = (yyvsp[0].node); }
#line 1986 "parser.tab.c"
    break;

  case 42: /* stmt: "return" expr ';'  */
#line 249 "parser.y"
                                    { (yyval.node) = new_node(N_RETURN, yylineno);
                                      (yyval.node)->left = (yyvsp[-1].node); }
#line 1993 "parser.tab.c"
    break;

  case 43: /* stmt: "return" ';'  */
#line 251 "parser.y"
                                    { (yyval.node) = new_node(N_RETURN, yylineno); }
#line 1999 "parser.tab.c"
    break;

  case 44: /* stmt: "break" ';'  */
#line 252 "parser.y"
                                    { (yyval.node) = new_node(N_BREAK, yylineno); }
#line 2005 "parser.tab.c"
    break;

  case 45: /* stmt: "continue" ';'  */
#line 253 "parser.y"
                                    { (yyval.node) = new_node(N_CONTINUE, yylineno); }
#line 2011 "parser.tab.c"
    break;

  case 46: /* stmt: "printf" '(' "string" printf_args ')' ';'  */
#line 255 "parser.y"
                                    { (yyval.node) = new_node(N_PRINTF, yylineno);
                                      (yyval.node)->str = (yyvsp[-3].sval);
                                      (yyval.node)->list = (yyvsp[-2].node); }
#line 2019 "parser.tab.c"
    break;

  case 47: /* stmt: error ';'  */
#line 258 "parser.y"
                                    { /* skip to the next ';' and keep parsing */
                                      yyerrok;
                                      (yyval.node) = new_node(N_EMPTY, yylineno); }
#line 2027 "parser.tab.c"
    break;

  case 48: /* printf_args: %empty  */
#line 264 "parser.y"
                                    { (yyval.node) = NULL; }
#line 2033 "parser.tab.c"
    break;

  case 49: /* printf_args: printf_args ',' expr  */
#line 265 "parser.y"
                                    { (yyval.node) = append_node((yyvsp[-2].node), (yyvsp[0].node)); }
#line 2039 "parser.tab.c"
    break;

  case 50: /* opt_expr: %empty  */
#line 269 "parser.y"
                                    { (yyval.node) = NULL; }
#line 2045 "parser.tab.c"
    break;

  case 51: /* opt_expr: expr  */
#line 270 "parser.y"
                                    { (yyval.node) = (yyvsp[0].node); }
#line 2051 "parser.tab.c"
    break;

  case 52: /* expr: expr '+' expr  */
#line 276 "parser.y"
                                    { (yyval.node) = make_binop(OP_ADD, (yyvsp[-2].node), (yyvsp[0].node)); }
#line 2057 "parser.tab.c"
    break;

  case 53: /* expr: expr '-' expr  */
#line 277 "parser.y"
                                    { (yyval.node) = make_binop(OP_SUB, (yyvsp[-2].node), (yyvsp[0].node)); }
#line 2063 "parser.tab.c"
    break;

  case 54: /* expr: expr '*' expr  */
#line 278 "parser.y"
                                    { (yyval.node) = make_binop(OP_MUL, (yyvsp[-2].node), (yyvsp[0].node)); }
#line 2069 "parser.tab.c"
    break;

  case 55: /* expr: expr '/' expr  */
#line 279 "parser.y"
                                    { (yyval.node) = make_binop(OP_DIV, (yyvsp[-2].node), (yyvsp[0].node)); }
#line 2075 "parser.tab.c"
    break;

  case 56: /* expr: expr '%' expr  */
#line 280 "parser.y"
                                    { (yyval.node) = make_binop(OP_MOD, (yyvsp[-2].node), (yyvsp[0].node)); }
#line 2081 "parser.tab.c"
    break;

  case 57: /* expr: expr '<' expr  */
#line 281 "parser.y"
                                    { (yyval.node) = make_binop(OP_LT, (yyvsp[-2].node), (yyvsp[0].node)); }
#line 2087 "parser.tab.c"
    break;

  case 58: /* expr: expr '>' expr  */
#line 282 "parser.y"
                                    { (yyval.node) = make_binop(OP_GT, (yyvsp[-2].node), (yyvsp[0].node)); }
#line 2093 "parser.tab.c"
    break;

  case 59: /* expr: expr "<=" expr  */
#line 283 "parser.y"
                                    { (yyval.node) = make_binop(OP_LE, (yyvsp[-2].node), (yyvsp[0].node)); }
#line 2099 "parser.tab.c"
    break;

  case 60: /* expr: expr ">=" expr  */
#line 284 "parser.y"
                                    { (yyval.node) = make_binop(OP_GE, (yyvsp[-2].node), (yyvsp[0].node)); }
#line 2105 "parser.tab.c"
    break;

  case 61: /* expr: expr "==" expr  */
#line 285 "parser.y"
                                    { (yyval.node) = make_binop(OP_EQ, (yyvsp[-2].node), (yyvsp[0].node)); }
#line 2111 "parser.tab.c"
    break;

  case 62: /* expr: expr "!=" expr  */
#line 286 "parser.y"
                                    { (yyval.node) = make_binop(OP_NE, (yyvsp[-2].node), (yyvsp[0].node)); }
#line 2117 "parser.tab.c"
    break;

  case 63: /* expr: expr "&&" expr  */
#line 287 "parser.y"
                                    { (yyval.node) = new_node(N_AND, yylineno);
                                      (yyval.node)->left = (yyvsp[-2].node);
                                      (yyval.node)->right = (yyvsp[0].node); }
#line 2125 "parser.tab.c"
    break;

  case 64: /* expr: expr "||" expr  */
#line 290 "parser.y"
                                    { (yyval.node) = new_node(N_OR, yylineno);
                                      (yyval.node)->left = (yyvsp[-2].node);
                                      (yyval.node)->right = (yyvsp[0].node); }
#line 2133 "parser.tab.c"
    break;

  case 65: /* expr: '!' expr  */
#line 293 "parser.y"
                                    { (yyval.node) = new_node(N_NOT, yylineno);
                                      (yyval.node)->left = (yyvsp[0].node); }
#line 2140 "parser.tab.c"
    break;

  case 66: /* expr: '-' expr  */
#line 295 "parser.y"
                                    { (yyval.node) = new_node(N_NEG, yylineno);
                                      (yyval.node)->left = (yyvsp[0].node); }
#line 2147 "parser.tab.c"
    break;

  case 67: /* expr: '(' type_spec ')' expr  */
#line 298 "parser.y"
                                    { (yyval.node) = new_node(N_CAST, yylineno);
                                      (yyval.node)->vtype = (yyvsp[-2].type);
                                      (yyval.node)->left = (yyvsp[0].node); }
#line 2155 "parser.tab.c"
    break;

  case 68: /* expr: '(' expr ')'  */
#line 301 "parser.y"
                                    { (yyval.node) = (yyvsp[-1].node); }
#line 2161 "parser.tab.c"
    break;

  case 69: /* expr: "integer constant"  */
#line 302 "parser.y"
                                    { (yyval.node) = make_int((yyvsp[0].ival)); }
#line 2167 "parser.tab.c"
    break;

  case 70: /* expr: "float constant"  */
#line 303 "parser.y"
                                    { (yyval.node) = new_node(N_FLOAT_LIT, yylineno);
                                      (yyval.node)->fval = (yyvsp[0].fval); }
#line 2174 "parser.tab.c"
    break;

  case 71: /* expr: lvalue  */
#line 305 "parser.y"
                                    { (yyval.node) = (yyvsp[0].node); }
#line 2180 "parser.tab.c"
    break;

  case 72: /* expr: "identifier" '(' arg_opt ')'  */
#line 306 "parser.y"
                                    { (yyval.node) = new_node(N_CALL, yylineno);
                                      (yyval.node)->name = (yyvsp[-3].sval);
                                      (yyval.node)->list = (yyvsp[-1].node); }
#line 2188 "parser.tab.c"
    break;

  case 73: /* expr: lvalue '=' expr  */
#line 309 "parser.y"
                                    { (yyval.node) = new_node(N_ASSIGN, yylineno);
                                      (yyval.node)->left = (yyvsp[-2].node);
                                      (yyval.node)->right = (yyvsp[0].node); }
#line 2196 "parser.tab.c"
    break;

  case 74: /* expr: lvalue "+=" expr  */
#line 312 "parser.y"
                                    { (yyval.node) = make_compound((yyvsp[-2].node), OP_ADD, (yyvsp[0].node)); }
#line 2202 "parser.tab.c"
    break;

  case 75: /* expr: lvalue "-=" expr  */
#line 313 "parser.y"
                                    { (yyval.node) = make_compound((yyvsp[-2].node), OP_SUB, (yyvsp[0].node)); }
#line 2208 "parser.tab.c"
    break;

  case 76: /* expr: lvalue "++"  */
#line 314 "parser.y"
                                    { (yyval.node) = make_compound((yyvsp[-1].node), OP_ADD, make_int(1)); }
#line 2214 "parser.tab.c"
    break;

  case 77: /* expr: lvalue "--"  */
#line 315 "parser.y"
                                    { (yyval.node) = make_compound((yyvsp[-1].node), OP_SUB, make_int(1)); }
#line 2220 "parser.tab.c"
    break;

  case 78: /* expr: "++" lvalue  */
#line 316 "parser.y"
                                    { (yyval.node) = make_compound((yyvsp[0].node), OP_ADD, make_int(1)); }
#line 2226 "parser.tab.c"
    break;

  case 79: /* expr: "--" lvalue  */
#line 317 "parser.y"
                                    { (yyval.node) = make_compound((yyvsp[0].node), OP_SUB, make_int(1)); }
#line 2232 "parser.tab.c"
    break;

  case 80: /* lvalue: "identifier"  */
#line 321 "parser.y"
                                    { (yyval.node) = new_node(N_ID, yylineno);
                                      (yyval.node)->name = (yyvsp[0].sval); }
#line 2239 "parser.tab.c"
    break;

  case 81: /* lvalue: "identifier" '[' expr ']'  */
#line 323 "parser.y"
                                    { (yyval.node) = new_node(N_INDEX, yylineno);
                                      (yyval.node)->name = (yyvsp[-3].sval);
                                      (yyval.node)->left = (yyvsp[-1].node); }
#line 2247 "parser.tab.c"
    break;

  case 82: /* lvalue: "identifier" '.' "identifier"  */
#line 326 "parser.y"
                                    { (yyval.node) = new_node(N_MEMBER, yylineno);
                                      (yyval.node)->name = (yyvsp[-2].sval);
                                      (yyval.node)->str = (yyvsp[0].sval); }
#line 2255 "parser.tab.c"
    break;

  case 83: /* arg_opt: %empty  */
#line 332 "parser.y"
                                    { (yyval.node) = NULL; }
#line 2261 "parser.tab.c"
    break;

  case 84: /* arg_opt: arg_list  */
#line 333 "parser.y"
                                    { (yyval.node) = (yyvsp[0].node); }
#line 2267 "parser.tab.c"
    break;

  case 85: /* arg_list: expr  */
#line 337 "parser.y"
                                    { (yyval.node) = (yyvsp[0].node); }
#line 2273 "parser.tab.c"
    break;

  case 86: /* arg_list: arg_list ',' expr  */
#line 338 "parser.y"
                                    { (yyval.node) = append_node((yyvsp[-2].node), (yyvsp[0].node)); }
#line 2279 "parser.tab.c"
    break;


#line 2283 "parser.tab.c"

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
  *++yylsp = yyloc;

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
      {
        yypcontext_t yyctx
          = {yyssp, yytoken, &yylloc};
        char const *yymsgp = YY_("syntax error");
        int yysyntax_error_status;
        yysyntax_error_status = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
        if (yysyntax_error_status == 0)
          yymsgp = yymsg;
        else if (yysyntax_error_status == -1)
          {
            if (yymsg != yymsgbuf)
              YYSTACK_FREE (yymsg);
            yymsg = YY_CAST (char *,
                             YYSTACK_ALLOC (YY_CAST (YYSIZE_T, yymsg_alloc)));
            if (yymsg)
              {
                yysyntax_error_status
                  = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
                yymsgp = yymsg;
              }
            else
              {
                yymsg = yymsgbuf;
                yymsg_alloc = sizeof yymsgbuf;
                yysyntax_error_status = YYENOMEM;
              }
          }
        yyerror (yymsgp);
        if (yysyntax_error_status == YYENOMEM)
          YYNOMEM;
      }
    }

  yyerror_range[1] = yylloc;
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
                      yytoken, &yylval, &yylloc);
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

      yyerror_range[1] = *yylsp;
      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp, yylsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  yyerror_range[2] = yylloc;
  ++yylsp;
  YYLLOC_DEFAULT (*yylsp, yyerror_range, 2);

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
                  yytoken, &yylval, &yylloc);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp, yylsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
  return yyresult;
}

#line 341 "parser.y"


void yyerror(const char *msg)
{
    printf("Syntax error (line %d): %s\n", yylineno, msg);
    syntax_errors++;
}
