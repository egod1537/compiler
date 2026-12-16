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
#line 1 "c.y"

#define YYSTYPE_IS_DECLARED 1
typedef long YYSTYPE;

#include "type.h"
#include "support.h"
#include <stdio.h>

#if defined(__clang__)
#pragma clang diagnostic ignored "-Wint-conversion"
#endif

int yylex(void);
void yyerror(char *);
extern int line_no, syntax_err;
extern A_NODE *root;
extern A_ID *current_id;
extern int current_level;
extern A_TYPE *int_type;

#line 92 "y.tab.c"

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

/* Use api.header.include to #include this header
   instead of duplicating it here.  */
#ifndef YY_YY_Y_TAB_H_INCLUDED
# define YY_YY_Y_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    IDENTIFIER = 258,              /* IDENTIFIER  */
    TYPE_IDENTIFIER = 259,         /* TYPE_IDENTIFIER  */
    FLOAT_CONSTANT = 260,          /* FLOAT_CONSTANT  */
    INTEGER_CONSTANT = 261,        /* INTEGER_CONSTANT  */
    CHARACTER_CONSTANT = 262,      /* CHARACTER_CONSTANT  */
    STRING_LITERAL = 263,          /* STRING_LITERAL  */
    PLUS = 264,                    /* PLUS  */
    MINUS = 265,                   /* MINUS  */
    PLUSPLUS = 266,                /* PLUSPLUS  */
    MINUSMINUS = 267,              /* MINUSMINUS  */
    AMP = 268,                     /* AMP  */
    BARBAR = 269,                  /* BARBAR  */
    AMPAMP = 270,                  /* AMPAMP  */
    ARROW = 271,                   /* ARROW  */
    SEMICOLON = 272,               /* SEMICOLON  */
    LSS = 273,                     /* LSS  */
    GTR = 274,                     /* GTR  */
    LEQ = 275,                     /* LEQ  */
    GEQ = 276,                     /* GEQ  */
    EQL = 277,                     /* EQL  */
    NEQ = 278,                     /* NEQ  */
    DOTDOTDOT = 279,               /* DOTDOTDOT  */
    LP = 280,                      /* LP  */
    RP = 281,                      /* RP  */
    LB = 282,                      /* LB  */
    RB = 283,                      /* RB  */
    LR = 284,                      /* LR  */
    RR = 285,                      /* RR  */
    PERIOD = 286,                  /* PERIOD  */
    COMMA = 287,                   /* COMMA  */
    EXCL = 288,                    /* EXCL  */
    STAR = 289,                    /* STAR  */
    SLASH = 290,                   /* SLASH  */
    PERCENT = 291,                 /* PERCENT  */
    ASSIGN = 292,                  /* ASSIGN  */
    COLON = 293,                   /* COLON  */
    AUTO_SYM = 294,                /* AUTO_SYM  */
    STATIC_SYM = 295,              /* STATIC_SYM  */
    TYPEDEF_SYM = 296,             /* TYPEDEF_SYM  */
    STRUCT_SYM = 297,              /* STRUCT_SYM  */
    ENUM_SYM = 298,                /* ENUM_SYM  */
    SIZEOF_SYM = 299,              /* SIZEOF_SYM  */
    UNION_SYM = 300,               /* UNION_SYM  */
    IF_SYM = 301,                  /* IF_SYM  */
    ELSE_SYM = 302,                /* ELSE_SYM  */
    WHILE_SYM = 303,               /* WHILE_SYM  */
    DO_SYM = 304,                  /* DO_SYM  */
    FOR_SYM = 305,                 /* FOR_SYM  */
    CONTINUE_SYM = 306,            /* CONTINUE_SYM  */
    BREAK_SYM = 307,               /* BREAK_SYM  */
    RETURN_SYM = 308,              /* RETURN_SYM  */
    SWITCH_SYM = 309,              /* SWITCH_SYM  */
    CASE_SYM = 310,                /* CASE_SYM  */
    DEFAULT_SYM = 311,             /* DEFAULT_SYM  */
    LSHIFT = 312,                  /* LSHIFT  */
    RSHIFT = 313                   /* RSHIFT  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef int YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_Y_TAB_H_INCLUDED  */
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_IDENTIFIER = 3,                 /* IDENTIFIER  */
  YYSYMBOL_TYPE_IDENTIFIER = 4,            /* TYPE_IDENTIFIER  */
  YYSYMBOL_FLOAT_CONSTANT = 5,             /* FLOAT_CONSTANT  */
  YYSYMBOL_INTEGER_CONSTANT = 6,           /* INTEGER_CONSTANT  */
  YYSYMBOL_CHARACTER_CONSTANT = 7,         /* CHARACTER_CONSTANT  */
  YYSYMBOL_STRING_LITERAL = 8,             /* STRING_LITERAL  */
  YYSYMBOL_PLUS = 9,                       /* PLUS  */
  YYSYMBOL_MINUS = 10,                     /* MINUS  */
  YYSYMBOL_PLUSPLUS = 11,                  /* PLUSPLUS  */
  YYSYMBOL_MINUSMINUS = 12,                /* MINUSMINUS  */
  YYSYMBOL_AMP = 13,                       /* AMP  */
  YYSYMBOL_BARBAR = 14,                    /* BARBAR  */
  YYSYMBOL_AMPAMP = 15,                    /* AMPAMP  */
  YYSYMBOL_ARROW = 16,                     /* ARROW  */
  YYSYMBOL_SEMICOLON = 17,                 /* SEMICOLON  */
  YYSYMBOL_LSS = 18,                       /* LSS  */
  YYSYMBOL_GTR = 19,                       /* GTR  */
  YYSYMBOL_LEQ = 20,                       /* LEQ  */
  YYSYMBOL_GEQ = 21,                       /* GEQ  */
  YYSYMBOL_EQL = 22,                       /* EQL  */
  YYSYMBOL_NEQ = 23,                       /* NEQ  */
  YYSYMBOL_DOTDOTDOT = 24,                 /* DOTDOTDOT  */
  YYSYMBOL_LP = 25,                        /* LP  */
  YYSYMBOL_RP = 26,                        /* RP  */
  YYSYMBOL_LB = 27,                        /* LB  */
  YYSYMBOL_RB = 28,                        /* RB  */
  YYSYMBOL_LR = 29,                        /* LR  */
  YYSYMBOL_RR = 30,                        /* RR  */
  YYSYMBOL_PERIOD = 31,                    /* PERIOD  */
  YYSYMBOL_COMMA = 32,                     /* COMMA  */
  YYSYMBOL_EXCL = 33,                      /* EXCL  */
  YYSYMBOL_STAR = 34,                      /* STAR  */
  YYSYMBOL_SLASH = 35,                     /* SLASH  */
  YYSYMBOL_PERCENT = 36,                   /* PERCENT  */
  YYSYMBOL_ASSIGN = 37,                    /* ASSIGN  */
  YYSYMBOL_COLON = 38,                     /* COLON  */
  YYSYMBOL_AUTO_SYM = 39,                  /* AUTO_SYM  */
  YYSYMBOL_STATIC_SYM = 40,                /* STATIC_SYM  */
  YYSYMBOL_TYPEDEF_SYM = 41,               /* TYPEDEF_SYM  */
  YYSYMBOL_STRUCT_SYM = 42,                /* STRUCT_SYM  */
  YYSYMBOL_ENUM_SYM = 43,                  /* ENUM_SYM  */
  YYSYMBOL_SIZEOF_SYM = 44,                /* SIZEOF_SYM  */
  YYSYMBOL_UNION_SYM = 45,                 /* UNION_SYM  */
  YYSYMBOL_IF_SYM = 46,                    /* IF_SYM  */
  YYSYMBOL_ELSE_SYM = 47,                  /* ELSE_SYM  */
  YYSYMBOL_WHILE_SYM = 48,                 /* WHILE_SYM  */
  YYSYMBOL_DO_SYM = 49,                    /* DO_SYM  */
  YYSYMBOL_FOR_SYM = 50,                   /* FOR_SYM  */
  YYSYMBOL_CONTINUE_SYM = 51,              /* CONTINUE_SYM  */
  YYSYMBOL_BREAK_SYM = 52,                 /* BREAK_SYM  */
  YYSYMBOL_RETURN_SYM = 53,                /* RETURN_SYM  */
  YYSYMBOL_SWITCH_SYM = 54,                /* SWITCH_SYM  */
  YYSYMBOL_CASE_SYM = 55,                  /* CASE_SYM  */
  YYSYMBOL_DEFAULT_SYM = 56,               /* DEFAULT_SYM  */
  YYSYMBOL_LSHIFT = 57,                    /* LSHIFT  */
  YYSYMBOL_RSHIFT = 58,                    /* RSHIFT  */
  YYSYMBOL_YYACCEPT = 59,                  /* $accept  */
  YYSYMBOL_program = 60,                   /* program  */
  YYSYMBOL_translation_unit = 61,          /* translation_unit  */
  YYSYMBOL_external_declaration = 62,      /* external_declaration  */
  YYSYMBOL_function_definition = 63,       /* function_definition  */
  YYSYMBOL_64_1 = 64,                      /* @1  */
  YYSYMBOL_65_2 = 65,                      /* @2  */
  YYSYMBOL_declaration_list_opt = 66,      /* declaration_list_opt  */
  YYSYMBOL_declaration_list = 67,          /* declaration_list  */
  YYSYMBOL_declaration = 68,               /* declaration  */
  YYSYMBOL_declaration_specifiers = 69,    /* declaration_specifiers  */
  YYSYMBOL_storage_class_specifier = 70,   /* storage_class_specifier  */
  YYSYMBOL_init_declarator_list_opt = 71,  /* init_declarator_list_opt  */
  YYSYMBOL_init_declarator_list = 72,      /* init_declarator_list  */
  YYSYMBOL_init_declarator = 73,           /* init_declarator  */
  YYSYMBOL_initializer = 74,               /* initializer  */
  YYSYMBOL_initializer_list = 75,          /* initializer_list  */
  YYSYMBOL_type_specifier = 76,            /* type_specifier  */
  YYSYMBOL_struct_type_specifier = 77,     /* struct_type_specifier  */
  YYSYMBOL_78_3 = 78,                      /* @3  */
  YYSYMBOL_79_4 = 79,                      /* @4  */
  YYSYMBOL_80_5 = 80,                      /* @5  */
  YYSYMBOL_81_6 = 81,                      /* @6  */
  YYSYMBOL_struct_or_union = 82,           /* struct_or_union  */
  YYSYMBOL_struct_declaration_list = 83,   /* struct_declaration_list  */
  YYSYMBOL_struct_declaration = 84,        /* struct_declaration  */
  YYSYMBOL_struct_declarator_list = 85,    /* struct_declarator_list  */
  YYSYMBOL_struct_declarator = 86,         /* struct_declarator  */
  YYSYMBOL_enum_type_specifier = 87,       /* enum_type_specifier  */
  YYSYMBOL_88_7 = 88,                      /* @7  */
  YYSYMBOL_89_8 = 89,                      /* @8  */
  YYSYMBOL_enumerator_list = 90,           /* enumerator_list  */
  YYSYMBOL_enumerator = 91,                /* enumerator  */
  YYSYMBOL_92_9 = 92,                      /* @9  */
  YYSYMBOL_declarator = 93,                /* declarator  */
  YYSYMBOL_pointer = 94,                   /* pointer  */
  YYSYMBOL_direct_declarator = 95,         /* direct_declarator  */
  YYSYMBOL_96_10 = 96,                     /* @10  */
  YYSYMBOL_parameter_type_list_opt = 97,   /* parameter_type_list_opt  */
  YYSYMBOL_parameter_type_list = 98,       /* parameter_type_list  */
  YYSYMBOL_parameter_list = 99,            /* parameter_list  */
  YYSYMBOL_parameter_declaration = 100,    /* parameter_declaration  */
  YYSYMBOL_abstract_declarator_opt = 101,  /* abstract_declarator_opt  */
  YYSYMBOL_abstract_declarator = 102,      /* abstract_declarator  */
  YYSYMBOL_direct_abstract_declarator = 103, /* direct_abstract_declarator  */
  YYSYMBOL_statement_list_opt = 104,       /* statement_list_opt  */
  YYSYMBOL_statement_list = 105,           /* statement_list  */
  YYSYMBOL_statement = 106,                /* statement  */
  YYSYMBOL_labeled_statement = 107,        /* labeled_statement  */
  YYSYMBOL_compound_statement = 108,       /* compound_statement  */
  YYSYMBOL_109_11 = 109,                   /* @11  */
  YYSYMBOL_expression_statement = 110,     /* expression_statement  */
  YYSYMBOL_selection_statement = 111,      /* selection_statement  */
  YYSYMBOL_iteration_statement = 112,      /* iteration_statement  */
  YYSYMBOL_for_expression = 113,           /* for_expression  */
  YYSYMBOL_expression_opt = 114,           /* expression_opt  */
  YYSYMBOL_jump_statement = 115,           /* jump_statement  */
  YYSYMBOL_arg_expression_list_opt = 116,  /* arg_expression_list_opt  */
  YYSYMBOL_arg_expression_list = 117,      /* arg_expression_list  */
  YYSYMBOL_constant_expression_opt = 118,  /* constant_expression_opt  */
  YYSYMBOL_constant_expression = 119,      /* constant_expression  */
  YYSYMBOL_expression = 120,               /* expression  */
  YYSYMBOL_comma_expression = 121,         /* comma_expression  */
  YYSYMBOL_assignment_expression = 122,    /* assignment_expression  */
  YYSYMBOL_conditional_expression = 123,   /* conditional_expression  */
  YYSYMBOL_logical_or_expression = 124,    /* logical_or_expression  */
  YYSYMBOL_logical_and_expression = 125,   /* logical_and_expression  */
  YYSYMBOL_bitwise_or_expression = 126,    /* bitwise_or_expression  */
  YYSYMBOL_bitwise_xor_expression = 127,   /* bitwise_xor_expression  */
  YYSYMBOL_bitwise_and_expression = 128,   /* bitwise_and_expression  */
  YYSYMBOL_equality_expression = 129,      /* equality_expression  */
  YYSYMBOL_relational_expression = 130,    /* relational_expression  */
  YYSYMBOL_shift_expression = 131,         /* shift_expression  */
  YYSYMBOL_additive_expression = 132,      /* additive_expression  */
  YYSYMBOL_multiplicative_expression = 133, /* multiplicative_expression  */
  YYSYMBOL_cast_expression = 134,          /* cast_expression  */
  YYSYMBOL_unary_expression = 135,         /* unary_expression  */
  YYSYMBOL_postfix_expression = 136,       /* postfix_expression  */
  YYSYMBOL_primary_expression = 137,       /* primary_expression  */
  YYSYMBOL_type_name = 138                 /* type_name  */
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
typedef yytype_int16 yy_state_t;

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
#define YYFINAL  29
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   489

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  59
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  80
/* YYNRULES -- Number of rules.  */
#define YYNRULES  179
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  299

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   313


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
      55,    56,    57,    58
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,    36,    36,    41,    42,    47,    48,    53,    52,    57,
      56,    63,    64,    68,    69,    74,    79,    81,    83,    85,
      90,    91,    92,    96,    97,   101,   102,   107,   108,   113,
     115,   119,   121,   126,   127,   128,   133,   134,   132,   138,
     139,   137,   142,   147,   148,   152,   153,   158,   163,   164,
     169,   174,   173,   178,   177,   181,   186,   187,   192,   195,
     194,   201,   203,   207,   208,   213,   214,   215,   218,   217,
     225,   226,   230,   231,   236,   237,   242,   244,   249,   250,
     254,   255,   256,   261,   262,   264,   266,   268,   273,   274,
     278,   280,   285,   286,   287,   288,   289,   290,   294,   296,
     301,   301,   308,   309,   314,   316,   318,   323,   325,   327,
     332,   337,   338,   342,   344,   346,   351,   352,   356,   358,
     363,   364,   368,   372,   376,   377,   382,   383,   388,   392,
     393,   398,   399,   404,   408,   412,   416,   417,   419,   424,
     425,   427,   429,   431,   436,   437,   439,   444,   445,   447,
     452,   453,   455,   457,   462,   463,   468,   469,   471,   473,
     475,   477,   479,   481,   483,   485,   490,   491,   493,   495,
     497,   499,   501,   506,   508,   510,   512,   514,   516,   520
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
  "\"end of file\"", "error", "\"invalid token\"", "IDENTIFIER",
  "TYPE_IDENTIFIER", "FLOAT_CONSTANT", "INTEGER_CONSTANT",
  "CHARACTER_CONSTANT", "STRING_LITERAL", "PLUS", "MINUS", "PLUSPLUS",
  "MINUSMINUS", "AMP", "BARBAR", "AMPAMP", "ARROW", "SEMICOLON", "LSS",
  "GTR", "LEQ", "GEQ", "EQL", "NEQ", "DOTDOTDOT", "LP", "RP", "LB", "RB",
  "LR", "RR", "PERIOD", "COMMA", "EXCL", "STAR", "SLASH", "PERCENT",
  "ASSIGN", "COLON", "AUTO_SYM", "STATIC_SYM", "TYPEDEF_SYM", "STRUCT_SYM",
  "ENUM_SYM", "SIZEOF_SYM", "UNION_SYM", "IF_SYM", "ELSE_SYM", "WHILE_SYM",
  "DO_SYM", "FOR_SYM", "CONTINUE_SYM", "BREAK_SYM", "RETURN_SYM",
  "SWITCH_SYM", "CASE_SYM", "DEFAULT_SYM", "LSHIFT", "RSHIFT", "$accept",
  "program", "translation_unit", "external_declaration",
  "function_definition", "@1", "@2", "declaration_list_opt",
  "declaration_list", "declaration", "declaration_specifiers",
  "storage_class_specifier", "init_declarator_list_opt",
  "init_declarator_list", "init_declarator", "initializer",
  "initializer_list", "type_specifier", "struct_type_specifier", "@3",
  "@4", "@5", "@6", "struct_or_union", "struct_declaration_list",
  "struct_declaration", "struct_declarator_list", "struct_declarator",
  "enum_type_specifier", "@7", "@8", "enumerator_list", "enumerator", "@9",
  "declarator", "pointer", "direct_declarator", "@10",
  "parameter_type_list_opt", "parameter_type_list", "parameter_list",
  "parameter_declaration", "abstract_declarator_opt",
  "abstract_declarator", "direct_abstract_declarator",
  "statement_list_opt", "statement_list", "statement", "labeled_statement",
  "compound_statement", "@11", "expression_statement",
  "selection_statement", "iteration_statement", "for_expression",
  "expression_opt", "jump_statement", "arg_expression_list_opt",
  "arg_expression_list", "constant_expression_opt", "constant_expression",
  "expression", "comma_expression", "assignment_expression",
  "conditional_expression", "logical_or_expression",
  "logical_and_expression", "bitwise_or_expression",
  "bitwise_xor_expression", "bitwise_and_expression",
  "equality_expression", "relational_expression", "shift_expression",
  "additive_expression", "multiplicative_expression", "cast_expression",
  "unary_expression", "postfix_expression", "primary_expression",
  "type_name", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-235)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-60)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     224,  -235,  -235,     6,   -20,  -235,  -235,  -235,  -235,     5,
    -235,    42,   224,  -235,  -235,  -235,     6,    31,    31,  -235,
     109,  -235,  -235,    21,    61,   106,  -235,   115,   124,  -235,
    -235,   166,   167,  -235,    -8,  -235,  -235,   180,   183,   185,
      61,  -235,   365,  -235,   189,   203,  -235,     6,   325,   185,
     191,  -235,  -235,  -235,    31,  -235,  -235,  -235,  -235,  -235,
     365,   365,   405,   405,   365,   282,   365,   365,   445,   194,
    -235,  -235,   209,   214,  -235,  -235,  -235,    25,   278,    78,
      54,    56,  -235,  -235,   199,  -235,   203,   205,   132,  -235,
    -235,   206,   325,  -235,  -235,  -235,   210,  -235,  -235,   104,
      31,     9,   220,  -235,   216,  -235,  -235,  -235,   365,  -235,
    -235,  -235,   133,   225,   218,  -235,   226,  -235,  -235,   282,
    -235,  -235,   365,   365,   365,   365,   365,   365,   365,   365,
     365,   365,   365,   365,   365,   365,   365,  -235,  -235,   251,
     365,   365,   252,   159,   219,  -235,   203,  -235,   162,   365,
     104,     6,    37,  -235,   228,    31,  -235,     6,    62,   365,
    -235,    12,  -235,  -235,   170,  -235,   340,   134,   177,  -235,
    -235,   365,   365,   233,   214,  -235,   278,   278,    78,    78,
      78,    78,    54,    54,    56,    56,  -235,  -235,  -235,  -235,
     234,   236,  -235,   242,  -235,  -235,   365,  -235,  -235,   325,
    -235,   139,    52,  -235,  -235,  -235,  -235,  -235,   246,   248,
     228,   250,   287,   288,   365,   281,   365,   270,   279,   228,
    -235,  -235,  -235,  -235,  -235,  -235,  -235,   293,  -235,   285,
     286,   289,   170,    31,   365,  -235,  -235,  -235,  -235,  -235,
    -235,   365,  -235,  -235,  -235,  -235,  -235,     6,   365,   365,
     265,   365,  -235,  -235,   297,  -235,   365,   280,   228,  -235,
    -235,  -235,  -235,  -235,  -235,   294,   291,  -235,  -235,   303,
     313,   315,   316,   324,  -235,   317,   228,  -235,  -235,  -235,
     228,   228,   365,   228,   365,   228,  -235,   298,  -235,   320,
    -235,   330,  -235,   228,   331,   365,  -235,  -235,  -235
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint8 yydefact[] =
{
       0,    65,    35,     0,    63,    20,    21,    22,    43,    53,
      44,     0,     2,     3,     5,     6,    23,    17,    16,    33,
      39,    34,     9,     0,    62,     0,    64,    55,     0,     1,
       4,     0,    24,    25,    27,    19,    18,    42,     0,     0,
      61,    68,   120,    66,     0,     0,    15,     0,     0,     0,
       0,    40,   100,    10,    70,   173,   175,   174,   176,   177,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     121,   122,   128,   129,   131,   133,   134,   135,   136,   139,
     144,   147,   150,   154,   156,   166,     0,    58,     0,    56,
      26,    27,     0,    28,    29,   126,   154,     8,    37,     0,
      11,    78,     0,    71,    72,    74,   163,   162,     0,   157,
     158,   159,    78,     0,   123,   124,     0,   161,   160,     0,
     164,    67,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   171,   172,     0,
     116,     0,     0,     0,     0,    54,     0,    31,     0,     0,
       0,     0,     0,    45,    88,    12,    13,    23,    70,   120,
      76,    81,    77,    79,    80,    69,     0,    70,    81,   179,
     178,     0,     0,     0,   130,   132,   137,   138,   140,   141,
     142,   143,   145,   146,   148,   149,   151,   152,   153,   170,
       0,   117,   118,     0,   169,    52,     0,    57,    30,     0,
     127,     0,     0,    48,    50,    41,    46,   102,     0,     0,
       0,     0,     0,     0,   111,     0,     0,     0,     0,    89,
      90,    92,    93,    94,    95,    96,    97,     0,    14,     0,
       0,     0,    82,    70,   120,    73,    75,   125,   155,   165,
     168,     0,   167,    60,    32,    38,    47,     0,     0,     0,
       0,   111,   114,   115,     0,   112,     0,     0,     0,   101,
      91,   103,    86,    83,    84,     0,     0,   119,    49,     0,
       0,     0,     0,     0,   113,     0,     0,    99,    87,    85,
       0,     0,     0,     0,   111,     0,    98,   104,   107,     0,
     109,     0,   106,     0,     0,   111,   105,   108,   110
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -235,  -235,  -235,   337,  -235,  -235,  -235,  -235,  -235,   -93,
      10,  -235,  -235,  -235,   304,   -62,  -235,   -67,  -235,  -235,
    -235,  -235,  -235,  -235,   202,  -141,  -235,   108,  -235,  -235,
    -235,   267,   211,  -235,    -3,    -1,   -19,  -235,   -53,  -235,
    -235,   190,   249,   -90,   -16,  -235,  -235,   -80,  -235,    60,
    -235,  -235,  -235,  -235,  -235,  -234,  -235,  -235,  -235,  -153,
    -178,   -63,  -235,   -43,   -26,  -235,   238,   239,  -235,  -235,
    -235,    16,   174,    41,    84,   -41,    -9,  -235,  -235,   244
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
       0,    11,    12,    13,    14,    49,    39,   154,   155,    15,
     101,    17,    31,    32,    33,    93,   148,    18,    19,    50,
     150,    38,    99,    20,   152,   153,   202,   203,    21,    44,
      28,    88,    89,   144,    22,    23,    24,    54,   229,   103,
     104,   105,   162,   163,   164,   218,   219,   220,   221,   222,
     100,   223,   224,   225,   272,   254,   226,   190,   191,    69,
      70,   227,   114,   115,    95,    72,    73,    74,    75,    76,
      77,    78,    79,    80,    81,    82,    96,    84,    85,   116
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      25,   102,   113,    26,    40,    94,   231,   156,    27,     1,
      16,   206,     1,    34,     4,     1,    71,   273,   243,   106,
     107,    -7,    16,   111,     1,   117,   118,    35,    36,    48,
     147,     3,   151,    83,   158,     2,   159,   158,   257,   159,
       4,     2,    29,     4,    91,   113,     3,   124,   125,    94,
     291,    83,    83,   109,   110,    83,   113,    83,    83,   120,
     206,   298,   228,   132,   133,     1,     2,   205,   230,   246,
       5,     6,     7,     8,     9,   112,    10,   230,   193,     8,
       9,   266,    10,   151,   247,   151,    41,   158,    42,   159,
     134,   135,   136,   186,   187,   188,     4,   192,   160,    53,
     161,     5,     6,     7,     8,     9,   200,    10,     2,    97,
     157,   168,    37,    83,    83,    83,    83,    83,    83,    83,
      83,    83,    83,    83,    83,    83,    83,    83,   237,   112,
     250,   238,    43,    71,   151,   130,   131,   244,     2,   260,
     176,   177,    40,     2,   -51,   232,     8,     9,   204,    10,
      83,   255,   232,    45,    91,    25,    94,   161,   167,   167,
     159,   159,   145,    83,   146,   157,   168,     4,     4,   245,
      71,   182,   183,     5,     6,     7,     8,     9,   277,    10,
     265,     8,     9,    46,    10,   269,   270,    83,   255,   195,
      71,   146,   198,   275,   199,   233,   286,   234,   267,    47,
     287,   288,   167,   290,   159,   292,    87,    83,    71,   -36,
     137,   138,    51,   296,    52,   139,   184,   185,    86,   289,
      98,   255,   121,   122,   140,    83,   141,     1,     2,   123,
     142,    55,   255,    56,    57,    58,    59,    60,    61,    62,
      63,    64,   -59,    48,   204,   207,   165,   149,   166,     3,
     171,   170,   172,    65,   189,   194,   196,    52,     4,   239,
     240,    66,    67,     5,     6,     7,     8,     9,   241,    10,
     242,   248,    68,   249,   208,   251,   209,   210,   211,   212,
     213,   214,   215,   216,   217,    55,     2,    56,    57,    58,
      59,    60,    61,    62,    63,    64,   126,   127,   128,   129,
     178,   179,   180,   181,   252,   253,   256,    65,   258,   259,
     261,   262,   263,   271,   274,    66,    67,   264,   276,   279,
     278,     5,     6,     7,     8,     9,    68,    10,    55,   280,
      56,    57,    58,    59,    60,    61,    62,    63,    64,   281,
     282,   284,   283,   285,     2,   293,   294,   295,   297,    30,
      65,    90,   201,   143,    92,   268,   236,   197,    66,    67,
     174,   169,   175,   173,   235,     0,     0,     0,    55,    68,
      56,    57,    58,    59,    60,    61,    62,    63,    64,     5,
       6,     7,     8,     9,     0,    10,     0,     0,     0,     0,
      65,     0,     0,     0,     0,     0,     0,     0,    66,    67,
       0,     0,     0,     0,     0,     0,     0,     0,    55,    68,
      56,    57,    58,    59,    60,    61,    62,    63,    64,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     108,     0,     0,     0,     0,     0,     0,     0,    66,    67,
       0,     0,     0,     0,     0,     0,     0,     0,    55,    68,
      56,    57,    58,    59,    60,    61,    62,    63,    64,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     119,     0,     0,     0,     0,     0,     0,     0,    66,    67,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    68
};

static const yytype_int16 yycheck[] =
{
       3,    54,    65,     4,    23,    48,   159,   100,     3,     3,
       0,   152,     3,    16,    34,     3,    42,   251,   196,    60,
      61,    29,    12,    64,     3,    66,    67,    17,    18,    37,
      92,    25,    99,    42,    25,     4,    27,    25,   216,    27,
      34,     4,     0,    34,    47,   108,    25,    22,    23,    92,
     284,    60,    61,    62,    63,    64,   119,    66,    67,    68,
     201,   295,   155,     9,    10,     3,     4,    30,   158,    17,
      39,    40,    41,    42,    43,    65,    45,   167,   141,    42,
      43,   234,    45,   150,    32,   152,    25,    25,    27,    27,
      34,    35,    36,   134,   135,   136,    34,   140,   101,    39,
     101,    39,    40,    41,    42,    43,   149,    45,     4,    49,
     100,   112,     3,   122,   123,   124,   125,   126,   127,   128,
     129,   130,   131,   132,   133,   134,   135,   136,   171,   119,
     210,   172,    26,   159,   201,    57,    58,   199,     4,   219,
     124,   125,   161,     4,    29,   161,    42,    43,   151,    45,
     159,   214,   168,    29,   157,   158,   199,   158,    25,    25,
      27,    27,    30,   172,    32,   155,   167,    34,    34,    30,
     196,   130,   131,    39,    40,    41,    42,    43,   258,    45,
     233,    42,    43,    17,    45,   248,   249,   196,   251,    30,
     216,    32,    30,   256,    32,    25,   276,    27,   241,    32,
     280,   281,    25,   283,    27,   285,     3,   216,   234,    29,
      11,    12,    29,   293,    29,    16,   132,   133,    29,   282,
      29,   284,    28,    14,    25,   234,    27,     3,     4,    15,
      31,     3,   295,     5,     6,     7,     8,     9,    10,    11,
      12,    13,    37,    37,   247,    17,    26,    37,    32,    25,
      32,    26,    26,    25,     3,     3,    37,    29,    34,    26,
      26,    33,    34,    39,    40,    41,    42,    43,    32,    45,
      28,    25,    44,    25,    46,    25,    48,    49,    50,    51,
      52,    53,    54,    55,    56,     3,     4,     5,     6,     7,
       8,     9,    10,    11,    12,    13,    18,    19,    20,    21,
     126,   127,   128,   129,    17,    17,    25,    25,    38,    30,
      17,    26,    26,    48,    17,    33,    34,    28,    38,    28,
      26,    39,    40,    41,    42,    43,    44,    45,     3,    26,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    26,
      25,    17,    26,    26,     4,    47,    26,    17,    17,    12,
      25,    47,   150,    86,    29,   247,   166,   146,    33,    34,
     122,   112,   123,   119,    24,    -1,    -1,    -1,     3,    44,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    39,
      40,    41,    42,    43,    -1,    45,    -1,    -1,    -1,    -1,
      25,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    33,    34,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,    44,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      25,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    33,    34,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,    44,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      25,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    33,    34,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    44
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,     3,     4,    25,    34,    39,    40,    41,    42,    43,
      45,    60,    61,    62,    63,    68,    69,    70,    76,    77,
      82,    87,    93,    94,    95,    93,    94,     3,    89,     0,
      62,    71,    72,    73,    93,    69,    69,     3,    80,    65,
      95,    25,    27,    26,    88,    29,    17,    32,    37,    64,
      78,    29,    29,   108,    96,     3,     5,     6,     7,     8,
       9,    10,    11,    12,    13,    25,    33,    34,    44,   118,
     119,   123,   124,   125,   126,   127,   128,   129,   130,   131,
     132,   133,   134,   135,   136,   137,    29,     3,    90,    91,
      73,    93,    29,    74,   122,   123,   135,   108,    29,    81,
     109,    69,    97,    98,    99,   100,   134,   134,    25,   135,
     135,   134,    69,   120,   121,   122,   138,   134,   134,    25,
     135,    28,    14,    15,    22,    23,    18,    19,    20,    21,
      57,    58,     9,    10,    34,    35,    36,    11,    12,    16,
      25,    27,    31,    90,    92,    30,    32,    74,    75,    37,
      79,    76,    83,    84,    66,    67,    68,    69,    25,    27,
      93,    94,   101,   102,   103,    26,    32,    25,    94,   101,
      26,    32,    26,   138,   125,   126,   130,   130,   131,   131,
     131,   131,   132,   132,   133,   133,   134,   134,   134,     3,
     116,   117,   122,   120,     3,    30,    37,    91,    30,    32,
     122,    83,    85,    86,    93,    30,    84,    17,    46,    48,
      49,    50,    51,    52,    53,    54,    55,    56,   104,   105,
     106,   107,   108,   110,   111,   112,   115,   120,    68,    97,
     102,   118,   103,    25,    27,    24,   100,   122,   134,    26,
      26,    32,    28,   119,    74,    30,    17,    32,    25,    25,
     106,    25,    17,    17,   114,   120,    25,   119,    38,    30,
     106,    17,    26,    26,    28,    97,   118,   122,    86,   120,
     120,    48,   113,   114,    17,   120,    38,   106,    26,    28,
      26,    26,    25,    26,    17,    26,   106,   106,   106,   120,
     106,   114,   106,    47,    26,    17,   106,    17,   114
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_uint8 yyr1[] =
{
       0,    59,    60,    61,    61,    62,    62,    64,    63,    65,
      63,    66,    66,    67,    67,    68,    69,    69,    69,    69,
      70,    70,    70,    71,    71,    72,    72,    73,    73,    74,
      74,    75,    75,    76,    76,    76,    78,    79,    77,    80,
      81,    77,    77,    82,    82,    83,    83,    84,    85,    85,
      86,    88,    87,    89,    87,    87,    90,    90,    91,    92,
      91,    93,    93,    94,    94,    95,    95,    95,    96,    95,
      97,    97,    98,    98,    99,    99,   100,   100,   101,   101,
     102,   102,   102,   103,   103,   103,   103,   103,   104,   104,
     105,   105,   106,   106,   106,   106,   106,   106,   107,   107,
     109,   108,   110,   110,   111,   111,   111,   112,   112,   112,
     113,   114,   114,   115,   115,   115,   116,   116,   117,   117,
     118,   118,   119,   120,   121,   121,   122,   122,   123,   124,
     124,   125,   125,   126,   127,   128,   129,   129,   129,   130,
     130,   130,   130,   130,   131,   131,   131,   132,   132,   132,
     133,   133,   133,   133,   134,   134,   135,   135,   135,   135,
     135,   135,   135,   135,   135,   135,   136,   136,   136,   136,
     136,   136,   136,   137,   137,   137,   137,   137,   137,   138
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     1,     2,     1,     1,     0,     4,     0,
       3,     0,     1,     1,     2,     3,     1,     1,     2,     2,
       1,     1,     1,     0,     1,     1,     3,     1,     3,     1,
       3,     1,     3,     1,     1,     1,     0,     0,     7,     0,
       0,     6,     2,     1,     1,     1,     2,     3,     1,     3,
       1,     0,     6,     0,     5,     2,     1,     3,     1,     0,
       4,     2,     1,     1,     2,     1,     3,     4,     0,     5,
       0,     1,     1,     3,     1,     3,     2,     2,     0,     1,
       1,     1,     2,     3,     3,     4,     3,     4,     0,     1,
       1,     2,     1,     1,     1,     1,     1,     1,     4,     3,
       0,     5,     1,     2,     5,     7,     5,     5,     7,     5,
       5,     0,     1,     3,     2,     2,     0,     1,     1,     3,
       0,     1,     1,     1,     1,     3,     1,     3,     1,     1,
       3,     1,     3,     1,     1,     1,     1,     3,     3,     1,
       3,     3,     3,     3,     1,     3,     3,     1,     3,     3,
       1,     3,     3,     3,     1,     4,     1,     2,     2,     2,
       2,     2,     2,     2,     2,     4,     1,     4,     4,     3,
       3,     2,     2,     1,     1,     1,     1,     1,     3,     2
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
  case 2: /* program: translation_unit  */
#line 37 "c.y"
    { root=makeNode(N_PROGRAM,NIL,yyvsp[0],NIL); checkForwardReference(); }
#line 1586 "y.tab.c"
    break;

  case 3: /* translation_unit: external_declaration  */
#line 41 "c.y"
                         { yyval=yyvsp[0]; }
#line 1592 "y.tab.c"
    break;

  case 4: /* translation_unit: translation_unit external_declaration  */
#line 43 "c.y"
    { yyval=linkDeclaratorList(yyvsp[-1],yyvsp[0]); }
#line 1598 "y.tab.c"
    break;

  case 5: /* external_declaration: function_definition  */
#line 47 "c.y"
                        { yyval=yyvsp[0]; }
#line 1604 "y.tab.c"
    break;

  case 6: /* external_declaration: declaration  */
#line 48 "c.y"
                { yyval=yyvsp[0]; }
#line 1610 "y.tab.c"
    break;

  case 7: /* @1: %empty  */
#line 53 "c.y"
    { yyval=setFunctionDeclaratorSpecifier(yyvsp[0],yyvsp[-1]); }
#line 1616 "y.tab.c"
    break;

  case 8: /* function_definition: declaration_specifiers declarator @1 compound_statement  */
#line 55 "c.y"
    { yyval=setFunctionDeclaratorBody(yyvsp[-1],yyvsp[0]);  }
#line 1622 "y.tab.c"
    break;

  case 9: /* @2: %empty  */
#line 57 "c.y"
    { yyval=setFunctionDeclaratorSpecifier(yyvsp[0],makeSpecifier(int_type,0)); }
#line 1628 "y.tab.c"
    break;

  case 10: /* function_definition: declarator @2 compound_statement  */
#line 59 "c.y"
    { yyval=setFunctionDeclaratorBody(yyvsp[-1],yyvsp[0]); }
#line 1634 "y.tab.c"
    break;

  case 11: /* declaration_list_opt: %empty  */
#line 63 "c.y"
    { yyval=NIL; }
#line 1640 "y.tab.c"
    break;

  case 12: /* declaration_list_opt: declaration_list  */
#line 64 "c.y"
                     { yyval=yyvsp[0]; }
#line 1646 "y.tab.c"
    break;

  case 13: /* declaration_list: declaration  */
#line 68 "c.y"
                { yyval=yyvsp[0]; }
#line 1652 "y.tab.c"
    break;

  case 14: /* declaration_list: declaration_list declaration  */
#line 70 "c.y"
    { yyval=linkDeclaratorList(yyvsp[-1],yyvsp[0]); }
#line 1658 "y.tab.c"
    break;

  case 15: /* declaration: declaration_specifiers init_declarator_list_opt SEMICOLON  */
#line 75 "c.y"
    { yyval=setDeclaratorListSpecifier(yyvsp[-1],yyvsp[-2]); }
#line 1664 "y.tab.c"
    break;

  case 16: /* declaration_specifiers: type_specifier  */
#line 80 "c.y"
    { yyval=makeSpecifier(yyvsp[0],0); }
#line 1670 "y.tab.c"
    break;

  case 17: /* declaration_specifiers: storage_class_specifier  */
#line 82 "c.y"
    { yyval=makeSpecifier(0,yyvsp[0]); }
#line 1676 "y.tab.c"
    break;

  case 18: /* declaration_specifiers: type_specifier declaration_specifiers  */
#line 84 "c.y"
    { yyval=updateSpecifier(yyvsp[0],yyvsp[-1],0); }
#line 1682 "y.tab.c"
    break;

  case 19: /* declaration_specifiers: storage_class_specifier declaration_specifiers  */
#line 86 "c.y"
    { yyval=updateSpecifier(yyvsp[0],0,yyvsp[-1]); }
#line 1688 "y.tab.c"
    break;

  case 20: /* storage_class_specifier: AUTO_SYM  */
#line 90 "c.y"
             { yyval=S_AUTO; }
#line 1694 "y.tab.c"
    break;

  case 21: /* storage_class_specifier: STATIC_SYM  */
#line 91 "c.y"
               { yyval=S_STATIC; }
#line 1700 "y.tab.c"
    break;

  case 22: /* storage_class_specifier: TYPEDEF_SYM  */
#line 92 "c.y"
                { yyval=S_TYPEDEF; }
#line 1706 "y.tab.c"
    break;

  case 23: /* init_declarator_list_opt: %empty  */
#line 96 "c.y"
    { yyval=makeDummyIdentifier(); }
#line 1712 "y.tab.c"
    break;

  case 24: /* init_declarator_list_opt: init_declarator_list  */
#line 97 "c.y"
                         { yyval=yyvsp[0]; }
#line 1718 "y.tab.c"
    break;

  case 25: /* init_declarator_list: init_declarator  */
#line 101 "c.y"
                    { yyval=yyvsp[0]; }
#line 1724 "y.tab.c"
    break;

  case 26: /* init_declarator_list: init_declarator_list COMMA init_declarator  */
#line 103 "c.y"
    { yyval=linkDeclaratorList(yyvsp[-2],yyvsp[0]); }
#line 1730 "y.tab.c"
    break;

  case 27: /* init_declarator: declarator  */
#line 107 "c.y"
               { yyval=yyvsp[0]; }
#line 1736 "y.tab.c"
    break;

  case 28: /* init_declarator: declarator ASSIGN initializer  */
#line 109 "c.y"
    { yyval=setDeclaratorInit(yyvsp[-2],yyvsp[0]); }
#line 1742 "y.tab.c"
    break;

  case 29: /* initializer: assignment_expression  */
#line 114 "c.y"
    { yyval=makeNode(N_INIT_LIST_ONE,NIL,yyvsp[0],NIL); }
#line 1748 "y.tab.c"
    break;

  case 30: /* initializer: LR initializer_list RR  */
#line 115 "c.y"
                           { yyval=yyvsp[-1]; }
#line 1754 "y.tab.c"
    break;

  case 31: /* initializer_list: initializer  */
#line 120 "c.y"
    { yyval=makeNode(N_INIT_LIST,yyvsp[0],NIL,makeNode(N_INIT_LIST_NIL,NIL,NIL,NIL)); }
#line 1760 "y.tab.c"
    break;

  case 32: /* initializer_list: initializer_list COMMA initializer  */
#line 122 "c.y"
    { yyval=makeNodeList(N_INIT_LIST,yyvsp[-2],yyvsp[0]); }
#line 1766 "y.tab.c"
    break;

  case 33: /* type_specifier: struct_type_specifier  */
#line 126 "c.y"
                          { yyval=yyvsp[0]; }
#line 1772 "y.tab.c"
    break;

  case 34: /* type_specifier: enum_type_specifier  */
#line 127 "c.y"
                        { yyval=yyvsp[0]; }
#line 1778 "y.tab.c"
    break;

  case 35: /* type_specifier: TYPE_IDENTIFIER  */
#line 128 "c.y"
                    { yyval=yyvsp[0]; }
#line 1784 "y.tab.c"
    break;

  case 36: /* @3: %empty  */
#line 133 "c.y"
    { yyval=setTypeStructOrEnumIdentifier(yyvsp[-1],yyvsp[0],ID_STRUCT); }
#line 1790 "y.tab.c"
    break;

  case 37: /* @4: %empty  */
#line 134 "c.y"
     { yyval=current_id; current_level++; }
#line 1796 "y.tab.c"
    break;

  case 38: /* struct_type_specifier: struct_or_union IDENTIFIER @3 LR @4 struct_declaration_list RR  */
#line 135 "c.y"
    { checkForwardReference(); yyval=setTypeField(yyvsp[-4],yyvsp[-1]); current_level--;
  current_id=yyvsp[-2]; }
#line 1803 "y.tab.c"
    break;

  case 39: /* @5: %empty  */
#line 138 "c.y"
    { yyval=makeType(yyvsp[0]); }
#line 1809 "y.tab.c"
    break;

  case 40: /* @6: %empty  */
#line 139 "c.y"
     { yyval=current_id; current_level++; }
#line 1815 "y.tab.c"
    break;

  case 41: /* struct_type_specifier: struct_or_union @5 LR @6 struct_declaration_list RR  */
#line 140 "c.y"
    { checkForwardReference(); yyval=setTypeField(yyvsp[-4],yyvsp[-1]); current_level--;
  current_id=yyvsp[-2]; }
#line 1822 "y.tab.c"
    break;

  case 42: /* struct_type_specifier: struct_or_union IDENTIFIER  */
#line 143 "c.y"
    { yyval=getTypeOfStructOrEnumRefIdentifier(yyvsp[-1],yyvsp[0],ID_STRUCT); }
#line 1828 "y.tab.c"
    break;

  case 43: /* struct_or_union: STRUCT_SYM  */
#line 147 "c.y"
               { yyval=T_STRUCT; }
#line 1834 "y.tab.c"
    break;

  case 44: /* struct_or_union: UNION_SYM  */
#line 148 "c.y"
              { yyval=T_UNION; }
#line 1840 "y.tab.c"
    break;

  case 45: /* struct_declaration_list: struct_declaration  */
#line 152 "c.y"
                       { yyval=yyvsp[0]; }
#line 1846 "y.tab.c"
    break;

  case 46: /* struct_declaration_list: struct_declaration_list struct_declaration  */
#line 154 "c.y"
    { yyval=linkDeclaratorList(yyvsp[-1],yyvsp[0]); }
#line 1852 "y.tab.c"
    break;

  case 47: /* struct_declaration: type_specifier struct_declarator_list SEMICOLON  */
#line 159 "c.y"
    { yyval=setStructDeclaratorListSpecifier(yyvsp[-1],yyvsp[-2]); }
#line 1858 "y.tab.c"
    break;

  case 48: /* struct_declarator_list: struct_declarator  */
#line 163 "c.y"
                      { yyval=yyvsp[0]; }
#line 1864 "y.tab.c"
    break;

  case 49: /* struct_declarator_list: struct_declarator_list COMMA struct_declarator  */
#line 165 "c.y"
    { yyval=linkDeclaratorList(yyvsp[-2],yyvsp[0]); }
#line 1870 "y.tab.c"
    break;

  case 50: /* struct_declarator: declarator  */
#line 169 "c.y"
               { yyval=yyvsp[0]; }
#line 1876 "y.tab.c"
    break;

  case 51: /* @7: %empty  */
#line 174 "c.y"
    { yyval=setTypeStructOrEnumIdentifier(T_ENUM,yyvsp[0],ID_ENUM); }
#line 1882 "y.tab.c"
    break;

  case 52: /* enum_type_specifier: ENUM_SYM IDENTIFIER @7 LR enumerator_list RR  */
#line 176 "c.y"
    { yyval=setTypeField(yyvsp[-3],yyvsp[-1]); }
#line 1888 "y.tab.c"
    break;

  case 53: /* @8: %empty  */
#line 178 "c.y"
    { yyval=makeType(T_ENUM); }
#line 1894 "y.tab.c"
    break;

  case 54: /* enum_type_specifier: ENUM_SYM @8 LR enumerator_list RR  */
#line 180 "c.y"
    { yyval=setTypeField(yyvsp[-3],yyvsp[-1]); }
#line 1900 "y.tab.c"
    break;

  case 55: /* enum_type_specifier: ENUM_SYM IDENTIFIER  */
#line 182 "c.y"
    { yyval=getTypeOfStructOrEnumRefIdentifier(T_ENUM,yyvsp[0],ID_ENUM); }
#line 1906 "y.tab.c"
    break;

  case 56: /* enumerator_list: enumerator  */
#line 186 "c.y"
               { yyval=yyvsp[0]; }
#line 1912 "y.tab.c"
    break;

  case 57: /* enumerator_list: enumerator_list COMMA enumerator  */
#line 188 "c.y"
    { yyval=linkDeclaratorList(yyvsp[-2],yyvsp[0]); }
#line 1918 "y.tab.c"
    break;

  case 58: /* enumerator: IDENTIFIER  */
#line 193 "c.y"
    { yyval=setDeclaratorKind(makeIdentifier(yyvsp[0]),ID_ENUM_LITERAL); }
#line 1924 "y.tab.c"
    break;

  case 59: /* @9: %empty  */
#line 195 "c.y"
    { yyval=setDeclaratorKind(makeIdentifier(yyvsp[0]),ID_ENUM_LITERAL); }
#line 1930 "y.tab.c"
    break;

  case 60: /* enumerator: IDENTIFIER @9 ASSIGN constant_expression  */
#line 197 "c.y"
    { yyval=setDeclaratorInit(yyvsp[-2],yyvsp[0]); }
#line 1936 "y.tab.c"
    break;

  case 61: /* declarator: pointer direct_declarator  */
#line 202 "c.y"
    { yyval=setDeclaratorElementType(yyvsp[0],yyvsp[-1]); }
#line 1942 "y.tab.c"
    break;

  case 62: /* declarator: direct_declarator  */
#line 203 "c.y"
                      { yyval=yyvsp[0]; }
#line 1948 "y.tab.c"
    break;

  case 63: /* pointer: STAR  */
#line 207 "c.y"
         { yyval=makeType(T_POINTER); }
#line 1954 "y.tab.c"
    break;

  case 64: /* pointer: STAR pointer  */
#line 209 "c.y"
    { yyval=setTypeElementType(yyvsp[0],makeType(T_POINTER)); }
#line 1960 "y.tab.c"
    break;

  case 65: /* direct_declarator: IDENTIFIER  */
#line 213 "c.y"
               { yyval=makeIdentifier(yyvsp[0]); }
#line 1966 "y.tab.c"
    break;

  case 66: /* direct_declarator: LP declarator RP  */
#line 214 "c.y"
                     { yyval=yyvsp[-1]; }
#line 1972 "y.tab.c"
    break;

  case 67: /* direct_declarator: direct_declarator LB constant_expression_opt RB  */
#line 216 "c.y"
    { yyval=setDeclaratorElementType(yyvsp[-3],setTypeExpr(makeType(T_ARRAY),yyvsp[-1])); }
#line 1978 "y.tab.c"
    break;

  case 68: /* @10: %empty  */
#line 218 "c.y"
    { yyval=current_id; current_level++; }
#line 1984 "y.tab.c"
    break;

  case 69: /* direct_declarator: direct_declarator LP @10 parameter_type_list_opt RP  */
#line 220 "c.y"
    { checkForwardReference(); current_id=yyvsp[-2]; current_level--;
  yyval=setDeclaratorElementType(yyvsp[-4],setTypeField(makeType(T_FUNC),yyvsp[-1])); }
#line 1991 "y.tab.c"
    break;

  case 70: /* parameter_type_list_opt: %empty  */
#line 225 "c.y"
    { yyval=NIL; }
#line 1997 "y.tab.c"
    break;

  case 71: /* parameter_type_list_opt: parameter_type_list  */
#line 226 "c.y"
                        { yyval= normalizeVoidParameterList(yyvsp[0]); }
#line 2003 "y.tab.c"
    break;

  case 72: /* parameter_type_list: parameter_list  */
#line 230 "c.y"
                   { yyval=yyvsp[0]; }
#line 2009 "y.tab.c"
    break;

  case 73: /* parameter_type_list: parameter_list COMMA DOTDOTDOT  */
#line 232 "c.y"
    { yyval=linkDeclaratorList(yyvsp[-2],setDeclaratorKind(makeDummyIdentifier(),ID_PARM)); }
#line 2015 "y.tab.c"
    break;

  case 74: /* parameter_list: parameter_declaration  */
#line 236 "c.y"
                          { yyval=yyvsp[0]; }
#line 2021 "y.tab.c"
    break;

  case 75: /* parameter_list: parameter_list COMMA parameter_declaration  */
#line 238 "c.y"
    { yyval=linkDeclaratorList(yyvsp[-2],yyvsp[0]); }
#line 2027 "y.tab.c"
    break;

  case 76: /* parameter_declaration: declaration_specifiers declarator  */
#line 243 "c.y"
    { yyval=setParameterDeclaratorSpecifier(yyvsp[0],yyvsp[-1]); }
#line 2033 "y.tab.c"
    break;

  case 77: /* parameter_declaration: declaration_specifiers abstract_declarator_opt  */
#line 245 "c.y"
    { yyval=setParameterDeclaratorSpecifier(setDeclaratorType(makeDummyIdentifier(),yyvsp[0]),yyvsp[-1]); }
#line 2039 "y.tab.c"
    break;

  case 78: /* abstract_declarator_opt: %empty  */
#line 249 "c.y"
    { yyval=NIL; }
#line 2045 "y.tab.c"
    break;

  case 79: /* abstract_declarator_opt: abstract_declarator  */
#line 250 "c.y"
                        { yyval=yyvsp[0]; }
#line 2051 "y.tab.c"
    break;

  case 80: /* abstract_declarator: direct_abstract_declarator  */
#line 254 "c.y"
                               { yyval=yyvsp[0]; }
#line 2057 "y.tab.c"
    break;

  case 81: /* abstract_declarator: pointer  */
#line 255 "c.y"
            { yyval=makeType(T_POINTER); }
#line 2063 "y.tab.c"
    break;

  case 82: /* abstract_declarator: pointer direct_abstract_declarator  */
#line 257 "c.y"
    { yyval=setTypeElementType(yyvsp[0],makeType(T_POINTER)); }
#line 2069 "y.tab.c"
    break;

  case 83: /* direct_abstract_declarator: LP abstract_declarator RP  */
#line 261 "c.y"
                              { yyval=yyvsp[-1]; }
#line 2075 "y.tab.c"
    break;

  case 84: /* direct_abstract_declarator: LB constant_expression_opt RB  */
#line 263 "c.y"
    { yyval=setTypeExpr(makeType(T_ARRAY),yyvsp[-1]); }
#line 2081 "y.tab.c"
    break;

  case 85: /* direct_abstract_declarator: direct_abstract_declarator LB constant_expression_opt RB  */
#line 265 "c.y"
    { yyval=setTypeElementType(yyvsp[-3],setTypeExpr(makeType(T_ARRAY),yyvsp[-1])); }
#line 2087 "y.tab.c"
    break;

  case 86: /* direct_abstract_declarator: LP parameter_type_list_opt RP  */
#line 267 "c.y"
    { yyval=setTypeExpr(makeType(T_FUNC),yyvsp[-1]); }
#line 2093 "y.tab.c"
    break;

  case 87: /* direct_abstract_declarator: direct_abstract_declarator LP parameter_type_list_opt RP  */
#line 269 "c.y"
    { yyval=setTypeElementType(yyvsp[-3],setTypeExpr(makeType(T_FUNC),yyvsp[-1])); }
#line 2099 "y.tab.c"
    break;

  case 88: /* statement_list_opt: %empty  */
#line 273 "c.y"
    { yyval=makeNode(N_STMT_LIST_NIL,NIL,NIL,NIL); }
#line 2105 "y.tab.c"
    break;

  case 89: /* statement_list_opt: statement_list  */
#line 274 "c.y"
                   { yyval=yyvsp[0]; }
#line 2111 "y.tab.c"
    break;

  case 90: /* statement_list: statement  */
#line 279 "c.y"
    { yyval=makeNode(N_STMT_LIST,yyvsp[0],NIL,makeNode(N_STMT_LIST_NIL,NIL,NIL,NIL)); }
#line 2117 "y.tab.c"
    break;

  case 91: /* statement_list: statement_list statement  */
#line 281 "c.y"
    { yyval=makeNodeList(N_STMT_LIST,yyvsp[-1],yyvsp[0]); }
#line 2123 "y.tab.c"
    break;

  case 92: /* statement: labeled_statement  */
#line 285 "c.y"
                      { yyval=yyvsp[0]; }
#line 2129 "y.tab.c"
    break;

  case 93: /* statement: compound_statement  */
#line 286 "c.y"
                       { yyval=yyvsp[0]; }
#line 2135 "y.tab.c"
    break;

  case 94: /* statement: expression_statement  */
#line 287 "c.y"
                         { yyval=yyvsp[0]; }
#line 2141 "y.tab.c"
    break;

  case 95: /* statement: selection_statement  */
#line 288 "c.y"
                        { yyval=yyvsp[0]; }
#line 2147 "y.tab.c"
    break;

  case 96: /* statement: iteration_statement  */
#line 289 "c.y"
                        { yyval=yyvsp[0]; }
#line 2153 "y.tab.c"
    break;

  case 97: /* statement: jump_statement  */
#line 290 "c.y"
                   { yyval=yyvsp[0]; }
#line 2159 "y.tab.c"
    break;

  case 98: /* labeled_statement: CASE_SYM constant_expression COLON statement  */
#line 295 "c.y"
    { yyval=makeNode(N_STMT_LABEL_CASE,yyvsp[-2],NIL,yyvsp[0]); }
#line 2165 "y.tab.c"
    break;

  case 99: /* labeled_statement: DEFAULT_SYM COLON statement  */
#line 297 "c.y"
    { yyval=makeNode(N_STMT_LABEL_DEFAULT,NIL,yyvsp[0],NIL); }
#line 2171 "y.tab.c"
    break;

  case 100: /* @11: %empty  */
#line 301 "c.y"
       { yyval=current_id; current_level++; }
#line 2177 "y.tab.c"
    break;

  case 101: /* compound_statement: LR @11 declaration_list_opt statement_list_opt RR  */
#line 303 "c.y"
    { checkForwardReference(); yyval=makeNode(N_STMT_COMPOUND,yyvsp[-2],NIL,yyvsp[-1]);
  current_id=yyvsp[-3]; current_level--; }
#line 2184 "y.tab.c"
    break;

  case 102: /* expression_statement: SEMICOLON  */
#line 308 "c.y"
              { yyval=makeNode(N_STMT_EMPTY,NIL,NIL,NIL); }
#line 2190 "y.tab.c"
    break;

  case 103: /* expression_statement: expression SEMICOLON  */
#line 310 "c.y"
    { yyval=makeNode(N_STMT_EXPRESSION,NIL,yyvsp[-1],NIL); }
#line 2196 "y.tab.c"
    break;

  case 104: /* selection_statement: IF_SYM LP expression RP statement  */
#line 315 "c.y"
    { yyval=makeNode(N_STMT_IF,yyvsp[-2],NIL,yyvsp[0]); }
#line 2202 "y.tab.c"
    break;

  case 105: /* selection_statement: IF_SYM LP expression RP statement ELSE_SYM statement  */
#line 317 "c.y"
    { yyval=makeNode(N_STMT_IF_ELSE,yyvsp[-4],yyvsp[-2],yyvsp[0]); }
#line 2208 "y.tab.c"
    break;

  case 106: /* selection_statement: SWITCH_SYM LP expression RP statement  */
#line 319 "c.y"
    { yyval=makeNode(N_STMT_SWITCH,yyvsp[-2],NIL,yyvsp[0]); }
#line 2214 "y.tab.c"
    break;

  case 107: /* iteration_statement: WHILE_SYM LP expression RP statement  */
#line 324 "c.y"
    { yyval=makeNode(N_STMT_WHILE,yyvsp[-2],NIL,yyvsp[0]); }
#line 2220 "y.tab.c"
    break;

  case 108: /* iteration_statement: DO_SYM statement WHILE_SYM LP expression RP SEMICOLON  */
#line 326 "c.y"
    { yyval=makeNode(N_STMT_DO,yyvsp[-5],NIL,yyvsp[-2]); }
#line 2226 "y.tab.c"
    break;

  case 109: /* iteration_statement: FOR_SYM LP for_expression RP statement  */
#line 328 "c.y"
    { yyval=makeNode(N_STMT_FOR,yyvsp[-2],NIL,yyvsp[0]); }
#line 2232 "y.tab.c"
    break;

  case 110: /* for_expression: expression_opt SEMICOLON expression_opt SEMICOLON expression_opt  */
#line 333 "c.y"
    { yyval=makeNode(N_FOR_EXP,yyvsp[-4],yyvsp[-2],yyvsp[0]); }
#line 2238 "y.tab.c"
    break;

  case 111: /* expression_opt: %empty  */
#line 337 "c.y"
                { yyval=NIL; }
#line 2244 "y.tab.c"
    break;

  case 112: /* expression_opt: expression  */
#line 338 "c.y"
               { yyval=yyvsp[0]; }
#line 2250 "y.tab.c"
    break;

  case 113: /* jump_statement: RETURN_SYM expression_opt SEMICOLON  */
#line 343 "c.y"
    { yyval=makeNode(N_STMT_RETURN,NIL,yyvsp[-1],NIL); }
#line 2256 "y.tab.c"
    break;

  case 114: /* jump_statement: CONTINUE_SYM SEMICOLON  */
#line 345 "c.y"
    { yyval=makeNode(N_STMT_CONTINUE,NIL,NIL,NIL); }
#line 2262 "y.tab.c"
    break;

  case 115: /* jump_statement: BREAK_SYM SEMICOLON  */
#line 347 "c.y"
    { yyval=makeNode(N_STMT_BREAK,NIL,NIL,NIL); }
#line 2268 "y.tab.c"
    break;

  case 116: /* arg_expression_list_opt: %empty  */
#line 351 "c.y"
    { yyval=makeNode(N_ARG_LIST_NIL,NIL,NIL,NIL); }
#line 2274 "y.tab.c"
    break;

  case 117: /* arg_expression_list_opt: arg_expression_list  */
#line 352 "c.y"
                        { yyval=yyvsp[0]; }
#line 2280 "y.tab.c"
    break;

  case 118: /* arg_expression_list: assignment_expression  */
#line 357 "c.y"
    { yyval=makeNode(N_ARG_LIST,yyvsp[0],NIL,makeNode(N_ARG_LIST_NIL,NIL,NIL,NIL)); }
#line 2286 "y.tab.c"
    break;

  case 119: /* arg_expression_list: arg_expression_list COMMA assignment_expression  */
#line 359 "c.y"
    { yyval=makeNodeList(N_ARG_LIST,yyvsp[-2],yyvsp[0]); }
#line 2292 "y.tab.c"
    break;

  case 120: /* constant_expression_opt: %empty  */
#line 363 "c.y"
    { yyval=NIL; }
#line 2298 "y.tab.c"
    break;

  case 121: /* constant_expression_opt: constant_expression  */
#line 364 "c.y"
                        { yyval=yyvsp[0]; }
#line 2304 "y.tab.c"
    break;

  case 122: /* constant_expression: conditional_expression  */
#line 368 "c.y"
                           { yyval=yyvsp[0]; }
#line 2310 "y.tab.c"
    break;

  case 123: /* expression: comma_expression  */
#line 372 "c.y"
                     { yyval=yyvsp[0]; }
#line 2316 "y.tab.c"
    break;

  case 124: /* comma_expression: assignment_expression  */
#line 376 "c.y"
                          { yyval=yyvsp[0]; }
#line 2322 "y.tab.c"
    break;

  case 125: /* comma_expression: comma_expression COMMA assignment_expression  */
#line 378 "c.y"
    {yyval = makeNode(N_EXP_COMMA, yyvsp[-2], NIL, yyvsp[0]);}
#line 2328 "y.tab.c"
    break;

  case 126: /* assignment_expression: conditional_expression  */
#line 382 "c.y"
                           { yyval=yyvsp[0]; }
#line 2334 "y.tab.c"
    break;

  case 127: /* assignment_expression: unary_expression ASSIGN assignment_expression  */
#line 384 "c.y"
    { yyval=makeNode(N_EXP_ASSIGN,yyvsp[-2],NIL,yyvsp[0]); }
#line 2340 "y.tab.c"
    break;

  case 128: /* conditional_expression: logical_or_expression  */
#line 388 "c.y"
                          { yyval=yyvsp[0]; }
#line 2346 "y.tab.c"
    break;

  case 129: /* logical_or_expression: logical_and_expression  */
#line 392 "c.y"
                           { yyval=yyvsp[0]; }
#line 2352 "y.tab.c"
    break;

  case 130: /* logical_or_expression: logical_or_expression BARBAR logical_and_expression  */
#line 394 "c.y"
    { yyval=makeNode(N_EXP_OR,yyvsp[-2],NIL,yyvsp[0]); }
#line 2358 "y.tab.c"
    break;

  case 131: /* logical_and_expression: bitwise_or_expression  */
#line 398 "c.y"
                          { yyval=yyvsp[0]; }
#line 2364 "y.tab.c"
    break;

  case 132: /* logical_and_expression: logical_and_expression AMPAMP bitwise_or_expression  */
#line 400 "c.y"
    { yyval=makeNode(N_EXP_AND,yyvsp[-2],NIL,yyvsp[0]); }
#line 2370 "y.tab.c"
    break;

  case 133: /* bitwise_or_expression: bitwise_xor_expression  */
#line 404 "c.y"
                           { yyval=yyvsp[0]; }
#line 2376 "y.tab.c"
    break;

  case 134: /* bitwise_xor_expression: bitwise_and_expression  */
#line 408 "c.y"
                           { yyval=yyvsp[0]; }
#line 2382 "y.tab.c"
    break;

  case 135: /* bitwise_and_expression: equality_expression  */
#line 412 "c.y"
                        { yyval=yyvsp[0]; }
#line 2388 "y.tab.c"
    break;

  case 136: /* equality_expression: relational_expression  */
#line 416 "c.y"
                          { yyval=yyvsp[0]; }
#line 2394 "y.tab.c"
    break;

  case 137: /* equality_expression: equality_expression EQL relational_expression  */
#line 418 "c.y"
    { yyval=makeNode(N_EXP_EQL,yyvsp[-2],NIL,yyvsp[0]); }
#line 2400 "y.tab.c"
    break;

  case 138: /* equality_expression: equality_expression NEQ relational_expression  */
#line 420 "c.y"
    { yyval=makeNode(N_EXP_NEQ,yyvsp[-2],NIL,yyvsp[0]); }
#line 2406 "y.tab.c"
    break;

  case 139: /* relational_expression: shift_expression  */
#line 424 "c.y"
                     { yyval=yyvsp[0]; }
#line 2412 "y.tab.c"
    break;

  case 140: /* relational_expression: relational_expression LSS shift_expression  */
#line 426 "c.y"
    { yyval=makeNode(N_EXP_LSS,yyvsp[-2],NIL,yyvsp[0]); }
#line 2418 "y.tab.c"
    break;

  case 141: /* relational_expression: relational_expression GTR shift_expression  */
#line 428 "c.y"
    { yyval=makeNode(N_EXP_GTR,yyvsp[-2],NIL,yyvsp[0]); }
#line 2424 "y.tab.c"
    break;

  case 142: /* relational_expression: relational_expression LEQ shift_expression  */
#line 430 "c.y"
    { yyval=makeNode(N_EXP_LEQ,yyvsp[-2],NIL,yyvsp[0]); }
#line 2430 "y.tab.c"
    break;

  case 143: /* relational_expression: relational_expression GEQ shift_expression  */
#line 432 "c.y"
    { yyval=makeNode(N_EXP_GEQ,yyvsp[-2],NIL,yyvsp[0]); }
#line 2436 "y.tab.c"
    break;

  case 144: /* shift_expression: additive_expression  */
#line 436 "c.y"
                        { yyval=yyvsp[0]; }
#line 2442 "y.tab.c"
    break;

  case 145: /* shift_expression: shift_expression LSHIFT additive_expression  */
#line 438 "c.y"
    {yyval = makeNode(N_EXP_LSHIFT, yyvsp[-2], NIL, yyvsp[0]);}
#line 2448 "y.tab.c"
    break;

  case 146: /* shift_expression: shift_expression RSHIFT additive_expression  */
#line 440 "c.y"
    {yyval = makeNode(N_EXP_RSHIFT, yyvsp[-2], NIL, yyvsp[0]);}
#line 2454 "y.tab.c"
    break;

  case 147: /* additive_expression: multiplicative_expression  */
#line 444 "c.y"
                              { yyval=yyvsp[0]; }
#line 2460 "y.tab.c"
    break;

  case 148: /* additive_expression: additive_expression PLUS multiplicative_expression  */
#line 446 "c.y"
    { yyval=makeNode(N_EXP_ADD,yyvsp[-2],NIL,yyvsp[0]); }
#line 2466 "y.tab.c"
    break;

  case 149: /* additive_expression: additive_expression MINUS multiplicative_expression  */
#line 448 "c.y"
    { yyval=makeNode(N_EXP_SUB,yyvsp[-2],NIL,yyvsp[0]); }
#line 2472 "y.tab.c"
    break;

  case 150: /* multiplicative_expression: cast_expression  */
#line 452 "c.y"
                    { yyval=yyvsp[0]; }
#line 2478 "y.tab.c"
    break;

  case 151: /* multiplicative_expression: multiplicative_expression STAR cast_expression  */
#line 454 "c.y"
    { yyval=makeNode(N_EXP_MUL,yyvsp[-2],NIL,yyvsp[0]); }
#line 2484 "y.tab.c"
    break;

  case 152: /* multiplicative_expression: multiplicative_expression SLASH cast_expression  */
#line 456 "c.y"
    { yyval=makeNode(N_EXP_DIV,yyvsp[-2],NIL,yyvsp[0]); }
#line 2490 "y.tab.c"
    break;

  case 153: /* multiplicative_expression: multiplicative_expression PERCENT cast_expression  */
#line 458 "c.y"
    { yyval=makeNode(N_EXP_MOD,yyvsp[-2],NIL,yyvsp[0]); }
#line 2496 "y.tab.c"
    break;

  case 154: /* cast_expression: unary_expression  */
#line 462 "c.y"
                     { yyval=yyvsp[0]; }
#line 2502 "y.tab.c"
    break;

  case 155: /* cast_expression: LP type_name RP cast_expression  */
#line 464 "c.y"
    { yyval=makeNode(N_EXP_CAST,yyvsp[-2],NIL,yyvsp[0]); }
#line 2508 "y.tab.c"
    break;

  case 156: /* unary_expression: postfix_expression  */
#line 468 "c.y"
                       { yyval=yyvsp[0]; }
#line 2514 "y.tab.c"
    break;

  case 157: /* unary_expression: PLUSPLUS unary_expression  */
#line 470 "c.y"
    { yyval=makeNode(N_EXP_PRE_INC,NIL,yyvsp[0],NIL); }
#line 2520 "y.tab.c"
    break;

  case 158: /* unary_expression: MINUSMINUS unary_expression  */
#line 472 "c.y"
    { yyval=makeNode(N_EXP_PRE_DEC,NIL,yyvsp[0],NIL); }
#line 2526 "y.tab.c"
    break;

  case 159: /* unary_expression: AMP cast_expression  */
#line 474 "c.y"
    { yyval=makeNode(N_EXP_AMP,NIL,yyvsp[0],NIL); }
#line 2532 "y.tab.c"
    break;

  case 160: /* unary_expression: STAR cast_expression  */
#line 476 "c.y"
    { yyval=makeNode(N_EXP_STAR,NIL,yyvsp[0],NIL); }
#line 2538 "y.tab.c"
    break;

  case 161: /* unary_expression: EXCL cast_expression  */
#line 478 "c.y"
    { yyval=makeNode(N_EXP_NOT,NIL,yyvsp[0],NIL); }
#line 2544 "y.tab.c"
    break;

  case 162: /* unary_expression: MINUS cast_expression  */
#line 480 "c.y"
    { yyval=makeNode(N_EXP_MINUS,NIL,yyvsp[0],NIL); }
#line 2550 "y.tab.c"
    break;

  case 163: /* unary_expression: PLUS cast_expression  */
#line 482 "c.y"
    { yyval=makeNode(N_EXP_PLUS,NIL,yyvsp[0],NIL); }
#line 2556 "y.tab.c"
    break;

  case 164: /* unary_expression: SIZEOF_SYM unary_expression  */
#line 484 "c.y"
    { yyval=makeNode(N_EXP_SIZE_EXP,NIL,yyvsp[0],NIL); }
#line 2562 "y.tab.c"
    break;

  case 165: /* unary_expression: SIZEOF_SYM LP type_name RP  */
#line 486 "c.y"
    { yyval=makeNode(N_EXP_SIZE_TYPE,NIL,yyvsp[-1],NIL); }
#line 2568 "y.tab.c"
    break;

  case 166: /* postfix_expression: primary_expression  */
#line 490 "c.y"
                       { yyval=yyvsp[0]; }
#line 2574 "y.tab.c"
    break;

  case 167: /* postfix_expression: postfix_expression LB expression RB  */
#line 492 "c.y"
    { yyval=makeNode(N_EXP_ARRAY,yyvsp[-3],NIL,yyvsp[-1]); }
#line 2580 "y.tab.c"
    break;

  case 168: /* postfix_expression: postfix_expression LP arg_expression_list_opt RP  */
#line 494 "c.y"
    { yyval=makeNode(N_EXP_FUNCTION_CALL,yyvsp[-3],NIL,yyvsp[-1]); }
#line 2586 "y.tab.c"
    break;

  case 169: /* postfix_expression: postfix_expression PERIOD IDENTIFIER  */
#line 496 "c.y"
    { yyval=makeNode(N_EXP_STRUCT,yyvsp[-2],NIL,yyvsp[0]); }
#line 2592 "y.tab.c"
    break;

  case 170: /* postfix_expression: postfix_expression ARROW IDENTIFIER  */
#line 498 "c.y"
    { yyval=makeNode(N_EXP_ARROW,yyvsp[-2],NIL,yyvsp[0]); }
#line 2598 "y.tab.c"
    break;

  case 171: /* postfix_expression: postfix_expression PLUSPLUS  */
#line 500 "c.y"
    { yyval=makeNode(N_EXP_POST_INC,NIL,yyvsp[-1],NIL); }
#line 2604 "y.tab.c"
    break;

  case 172: /* postfix_expression: postfix_expression MINUSMINUS  */
#line 502 "c.y"
    { yyval=makeNode(N_EXP_POST_DEC,NIL,yyvsp[-1],NIL); }
#line 2610 "y.tab.c"
    break;

  case 173: /* primary_expression: IDENTIFIER  */
#line 507 "c.y"
    { yyval=makeNode(N_EXP_IDENT,NIL,getIdentifierDeclared(yyvsp[0]),NIL); }
#line 2616 "y.tab.c"
    break;

  case 174: /* primary_expression: INTEGER_CONSTANT  */
#line 509 "c.y"
    { yyval=makeNode(N_EXP_INT_CONST,NIL,yyvsp[0],NIL); }
#line 2622 "y.tab.c"
    break;

  case 175: /* primary_expression: FLOAT_CONSTANT  */
#line 511 "c.y"
    { yyval=makeNode(N_EXP_FLOAT_CONST,NIL,yyvsp[0],NIL); }
#line 2628 "y.tab.c"
    break;

  case 176: /* primary_expression: CHARACTER_CONSTANT  */
#line 513 "c.y"
    { yyval=makeNode(N_EXP_CHAR_CONST,NIL,yyvsp[0],NIL); }
#line 2634 "y.tab.c"
    break;

  case 177: /* primary_expression: STRING_LITERAL  */
#line 515 "c.y"
    { yyval=makeNode(N_EXP_STRING_LITERAL,NIL,yyvsp[0],NIL); }
#line 2640 "y.tab.c"
    break;

  case 178: /* primary_expression: LP expression RP  */
#line 516 "c.y"
                     { yyval=yyvsp[-1]; }
#line 2646 "y.tab.c"
    break;

  case 179: /* type_name: declaration_specifiers abstract_declarator_opt  */
#line 521 "c.y"
    { yyval=setTypeNameSpecifier(yyvsp[0],yyvsp[-1]); }
#line 2652 "y.tab.c"
    break;


#line 2656 "y.tab.c"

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

#line 524 "c.y"

extern char *yytext;
void yyerror(char *s)
{
    syntax_err++;
    printf("line %d: %s near %s \n",line_no,s,yytext);
}
