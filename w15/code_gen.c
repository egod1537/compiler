#include "support.h"

BOOLEAN isArrayType(A_TYPE *);
BOOLEAN isFloatType(A_TYPE *);
#include "type.h"
#include <float.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
typedef enum op {
  OP_NULL,
  LOD,
  LDX,
  LDXB,
  LDA,
  LITI,
  STO,
  STOB,
  STX,
  STXB,
  SUBI,
  SUBF,
  DIVI,
  DIVF,
  ADDI,
  ADDF,
  OFFSET,
  MULI,
  MULF,
  MOD,
  LSSI,
  LSSF,
  GTRI,
  GTRF,
  LEQI,
  LEQF,
  GEQI,
  GEQF,
  NEQI,
  NEQF,
  EQLI,
  EQLF,
  NOT,
  OR,
  AND,
  CVTI,
  CVTF,
  JPC,
  JPCR,
  JMP,
  JPT,
  JPTR,
  INT,
  INCI,
  INCF,
  DECI,
  DECF,
  SUP,
  CAL,
  ADDR,
  RET,
  MINUSI,
  MINUSF,
  CHK,
  LDI,
  LDIB,
  SWITCH,
  SWVALUE,
  SWDEFAULT,
  SWLABEL,
  SWEND,
  POP,
  POPB
} OPCODE;
char *opcode_name[] = {
    "OP_NULL", "LOD",     "LDX",       "LDXB",    "LDA",   "LITI", "STO",
    "STOB",    "STX",     "STXB",      "SUBI",    "SUBF",  "DIVI", "DIVF",
    "ADDI",    "ADDF",    "OFFSET",    "MULI",    "MULF",  "MOD",  "LSSI",
    "LSSF",    "GTRI",    "GTRF",      "LEQI",    "LEQF",  "GEQI", "GEQF",
    "NEQI",    "NEQF",    "EQLI",      "EQLF",    "NOT",   "OR",   "AND",
    "CVTI",    "CVTF",    "JPC",       "JPCR",    "JMP",   "JPT",  "JPTR",
    "INT",     "INCI",    "INCF",      "DECI",    "DECF",  "SUP",  "CAL",
    "ADDR",    "RET",     "MINUSI",    "MINUSF",  "CHK",   "LDI",  "LDIB",
    "SWITCH",  "SWVALUE", "SWDEFAULT", "SWLABEL", "SWEND", "POP",  "POPB"};

typedef enum { SW_VALUE, SW_DEFAULT } SW_KIND;
typedef struct sw {
  SW_KIND kind;
  int val;
  int label;
} A_SWITCH;
#define SWITCH_TABLE_SIZE 100

void code_generation(A_NODE *);

void gen_literal_table();
void gen_program(A_NODE *);
void gen_expression(A_NODE *);
void gen_expression_left(A_NODE *);
void gen_arg_expression(A_NODE *);
void gen_statement(A_NODE *, int, int, A_SWITCH[], int *);
void gen_statement_list(A_NODE *, int, int, A_SWITCH[], int *);
void gen_initializer_global(A_NODE *, A_TYPE *, int);
void gen_initializer_local(A_NODE *, A_TYPE *, int);
void gen_declaration_list(A_ID *);
void gen_declaration(A_ID *);
void gen_code_i(OPCODE, int, int);
void gen_code_f(OPCODE, int, float);
void gen_code_s(OPCODE, int, char *);
void gen_code_l(OPCODE, int, int);
void gen_label_number(int);
void gen_label_name(char *);
void gen_error();
static void gen_switch_label(A_SWITCH[], int *, SW_KIND, int, int);

int get_label();

int label_no = 0;
int gen_err = 0;
static int switch_addr;

extern FILE *fout;
extern A_TYPE *int_type, *float_type, *char_type, *void_type, *string_type;
extern A_LITERAL literal_table[];
extern int literal_no;

void code_generation(A_NODE *node) {
  gen_program(node);
  gen_literal_table();
}

void gen_literal_table() {
  int i;
  for (i = 1; i <= literal_no; i++) {
    fprintf(fout, ".literal %5d  ", literal_table[i].addr);
    if (literal_table[i].type == int_type)
      fprintf(fout, "%d\n", literal_table[i].value.i);
    else if (literal_table[i].type == float_type)
      fprintf(fout, "%f\n", literal_table[i].value.f);
    else if (literal_table[i].type == char_type)
      fprintf(fout, "%d\n", literal_table[i].value.c);
    else if (literal_table[i].type == string_type)
      fprintf(fout, "%s\n", literal_table[i].value.s);
  }
}

static BOOLEAN has_switch(A_NODE *node) {
  if (!node)
    return FALSE;
  switch (node->name) {
  case N_STMT_SWITCH:
    return TRUE;
  case N_STMT_COMPOUND:
  case N_STMT_IF:
  case N_STMT_WHILE:
  case N_STMT_FOR:
    return has_switch(node->rlink);
  case N_STMT_DO:
    return has_switch(node->llink);
  case N_STMT_IF_ELSE:
    return has_switch(node->clink) || has_switch(node->rlink);
  case N_STMT_LIST:
    return has_switch(node->llink) || has_switch(node->rlink);
  default:
    return FALSE;
  }
}

void gen_program(A_NODE *node) {
  A_ID *id;
  int size = node->value;
  switch (node->name) {
  case N_PROGRAM:
    for (id = node->clink; id; id = id->link) {
      if (id->kind == ID_FUNC && has_switch(id->type->expr)) {
        /* Semantic analysis has already placed all globals and literals. */
        switch_addr = (size + 3) / 4 * 4;
        size = switch_addr + 4;
        break;
      }
    }
    gen_code_i(INT, 0, size);
    gen_code_s(SUP, 0, "main");
    gen_code_i(RET, 0, 0);
    gen_declaration_list(node->clink);
    break;
  default:
    gen_error(100, node->line);
    break;
  }
}

void gen_expression(A_NODE *node) {
  A_ID *id;
  A_TYPE *t;
  int i, ll;
  switch (node->name) {
  case N_EXP_IDENT:
    id = node->clink;
    t = id->type;
    switch (id->kind) {
    case ID_VAR:
    case ID_PARM:
      switch (t->kind) {
      case T_ENUM:
      case T_POINTER:
        gen_code_i(LOD, id->level, id->address);
        break;
      case T_ARRAY:
        if (id->kind == ID_VAR)
          gen_code_i(LDA, id->level, id->address);
        else
          gen_code_i(LOD, id->level, id->address);
        break;
      case T_STRUCT:
        gen_error(24, node->line, "T_STRUCT");
      case T_UNION:
        gen_code_i(LDA, id->level, id->address);
        i = id->type->size;
        gen_code_i(LDI, 0, i % 4 ? i / 4 + 1 : i / 4);
        break;
      default:
        gen_error(11, id->line);
        break;
      }
      break;
    case ID_ENUM_LITERAL:
      gen_code_i(LITI, 0, NODE_TO_INT(id->init));
      break;
    default:
      gen_error(11, node->line);
      break;
    }
    break;
  case N_EXP_INT_CONST:
    gen_code_i(LITI, 0, NODE_TO_INT(node->clink));
    break;
  case N_EXP_FLOAT_CONST:
    i = NODE_TO_INT(node->clink);
    gen_code_i(LOD, 0, literal_table[i].addr);
    break;
  case N_EXP_CHAR_CONST:
    gen_code_i(LITI, 0, NODE_TO_INT(node->clink));
    break;
  case N_EXP_STRING_LITERAL:
    i = NODE_TO_INT(node->clink);
    gen_code_i(LDA, 0, literal_table[i].addr);
    break;
  case N_EXP_ARRAY:
    gen_expression(node->llink);
    gen_expression(node->rlink);
    // gen_code_i(CHK,0,node->llink->type->expr);
    if (node->type->size > 1) {
      gen_code_i(LITI, 0, node->type->size);
      gen_code_i(MULI, 0, 0);
    }
    gen_code_i(OFFSET, 0, 0);
    if (!isArrayType(node->type)) {
      i = node->type->size;
      if (i == 1)
        gen_code_i(LDIB, 0, 0);
      else
        gen_code_i(LDI, 0, i % 4 ? i / 4 + 1 : i / 4);
    }
    break;
  case N_EXP_FUNCTION_CALL:
    t = node->llink->type;
    i = t->element_type->element_type->size;
    if (i % 4)
      i = i / 4 * 4 + 4;
    if (node->rlink) {
      gen_code_i(INT, 0, 12 + i);
      gen_arg_expression(node->rlink);
      gen_code_i(POP, 0, node->rlink->value / 4 + 3);
    } else
      gen_code_i(INT, 0, i);
    gen_expression(node->llink);
    gen_code_i(CAL, 0, 0);
    break;
  case N_EXP_STRUCT:
    gen_expression_left(node);

    if (!isArrayType(node->type)) {
      i = node->type->size;
      if (i == 1)
        gen_code_i(LDIB, 0, 0);
      else
        gen_code_i(LDI, 0, i % 4 ? i / 4 + 1 : i / 4);
    }
    break;
  case N_EXP_ARROW:
    gen_expression(node->llink);
    id = node->rlink;
    if (id->address > 0) {
      gen_code_i(LITI, 0, id->address);
      gen_code_i(OFFSET, 0, 0);
    }
    if (!isArrayType(node->type)) {
      i = node->type->size;
      if (i == 1)
        gen_code_i(LDIB, 0, 0);
      else
        gen_code_i(LDI, 0, i % 4 ? i / 4 + 1 : i / 4);
    }
    break;
  case N_EXP_POST_INC:
    gen_expression(node->clink);
    gen_expression_left(node->clink);
    t = node->type;
    if (node->type->size == 1)
      gen_code_i(LDXB, 0, 0);
    else
      gen_code_i(LDX, 0, 1);
    if (isPointerOrArrayType(node->type)) {
      gen_code_i(LITI, 0, node->type->element_type->size);
      gen_code_i(ADDI, 0, 0);
    } else if (isFloatType(node->type))
      gen_code_i(INCF, 0, 0);
    else
      gen_code_i(INCI, 0, 0);
    if (node->type->size == 1)
      gen_code_i(STOB, 0, 0);
    else
      gen_code_i(STO, 0, 1);
    break;
  case N_EXP_POST_DEC:
    gen_expression(node->clink);
    gen_expression_left(node->clink);
    t = node->type;
    if (node->type->size == 1)
      gen_code_i(LDXB, 0, 0);
    else
      gen_code_i(LDX, 0, 1);
    if (isPointerOrArrayType(node->type)) {
      gen_code_i(LITI, 0, node->type->element_type->size);
      gen_code_i(SUBI, 0, 0);
    } else if (isFloatType(node->type))
      gen_code_i(DECF, 0, 0);
    else
      gen_code_i(DECI, 0, 0);
    if (node->type->size == 1)
      gen_code_i(STOB, 0, 0);
    else
      gen_code_i(STO, 0, 1);
    break;
  case N_EXP_PRE_INC:
    gen_expression_left(node->clink);
    t = node->type;
    if (node->type->size == 1)
      gen_code_i(LDXB, 0, 0);
    else
      gen_code_i(LDX, 0, 1);
    if (isPointerOrArrayType(node->type)) {
      gen_code_i(LITI, 0, node->type->element_type->size);
      gen_code_i(ADDI, 0, 0);
    } else if (isFloatType(node->type))
      gen_code_i(INCF, 0, 0);
    else
      gen_code_i(INCI, 0, 0);
    if (node->type->size == 1)
      gen_code_i(STXB, 0, 0);
    else
      gen_code_i(STX, 0, 1);
    break;
  case N_EXP_PRE_DEC:
    gen_expression_left(node->clink);
    t = node->type;
    if (node->type->size == 1)
      gen_code_i(LDXB, 0, 0);
    else
      gen_code_i(LDX, 0, 1);
    if (isPointerOrArrayType(node->type)) {
      gen_code_i(LITI, 0, node->type->element_type->size);
      gen_code_i(SUBI, 0, 0);
    } else if (isFloatType(node->type))
      gen_code_i(DECF, 0, 0);
    else
      gen_code_i(DECI, 0, 0);
    if (node->type->size == 1)
      gen_code_i(STXB, 0, 0);
    else
      gen_code_i(STX, 0, 1);
    break;
  case N_EXP_NOT:
    gen_expression(node->clink);
    gen_code_i(NOT, 0, 0);
    break;
  case N_EXP_PLUS:
    gen_expression(node->clink);
    break;
  case N_EXP_MINUS:
    gen_expression(node->clink);
    if (isFloatType(node->type))
      gen_code_i(MINUSF, 0, 0);
    else
      gen_code_i(MINUSI, 0, 0);
    break;
  case N_EXP_AMP:
    gen_expression_left(node->clink);
    break;
  case N_EXP_STAR:
    gen_expression(node->clink);
    i = node->type->size;
    if (i == 1)
      gen_code_i(LDIB, 0, 0);
    else
      gen_code_i(LDI, 0, i % 4 ? i / 4 + 1 : i / 4);
    break;
  case N_EXP_SIZE_EXP:
    gen_code_i(LITI, 0, NODE_TO_INT(node->clink));
    break;
  case N_EXP_SIZE_TYPE:
    gen_code_i(LITI, 0, NODE_TO_INT(node->clink));
    break;
  case N_EXP_CAST:
    gen_expression(node->rlink);
    if (node->type != node->rlink->type)
      if (isFloatType(node->type))
        gen_code_i(CVTF, 0, 0);
      else if (isFloatType(node->rlink->type))
        gen_code_i(CVTI, 0, 0);
    break;
  case N_EXP_MUL:
    gen_expression(node->llink);
    gen_expression(node->rlink);
    if (isFloatType(node->type))
      gen_code_i(MULF, 0, 0);
    else
      gen_code_i(MULI, 0, 0);
    break;
  case N_EXP_DIV:
    gen_expression(node->llink);
    gen_expression(node->rlink);
    if (isFloatType(node->type))
      gen_code_i(DIVF, 0, 0);
    else
      gen_code_i(DIVI, 0, 0);
    break;
  case N_EXP_MOD:
    gen_expression(node->llink);
    gen_expression(node->rlink);
    gen_code_i(MOD, 0, 0);
    break;
  case N_EXP_ADD:
    gen_expression(node->llink);
    if (isPointerOrArrayType(node->rlink->type)) {
      gen_code_i(LITI, 0, node->rlink->type->element_type->size);
      gen_code_i(MULI, 0, 0);
    }
    gen_expression(node->rlink);
    if (isPointerOrArrayType(node->llink->type)) {
      gen_code_i(LITI, 0, node->llink->type->element_type->size);
      gen_code_i(MULI, 0, 0);
    }
    if (isFloatType(node->type))
      gen_code_i(ADDF, 0, 0);
    else
      gen_code_i(ADDI, 0, 0);
    break;
  case N_EXP_SUB:
    gen_expression(node->llink);
    gen_expression(node->rlink);
    if (isPointerOrArrayType(node->llink->type) &&
        !isPointerOrArrayType(node->rlink->type)) {
      gen_code_i(LITI, 0, node->llink->type->element_type->size);
      gen_code_i(MULI, 0, 0);
    }
    if (isFloatType(node->type))
      gen_code_i(SUBF, 0, 0);
    else
      gen_code_i(SUBI, 0, 0);
    break;
  case N_EXP_LSS:
    gen_expression(node->llink);
    gen_expression(node->rlink);
    if (isFloatType(node->llink->type))
      gen_code_i(LSSF, 0, 0);
    else
      gen_code_i(LSSI, 0, 0);
    break;
  case N_EXP_GTR:
    gen_expression(node->llink);
    gen_expression(node->rlink);
    if (isFloatType(node->llink->type))
      gen_code_i(GTRF, 0, 0);
    else
      gen_code_i(GTRI, 0, 0);
    break;
  case N_EXP_LEQ:
    gen_expression(node->llink);
    gen_expression(node->rlink);
    if (isFloatType(node->llink->type))
      gen_code_i(LEQF, 0, 0);
    else
      gen_code_i(LEQI, 0, 0);
    break;
  case N_EXP_GEQ:
    gen_expression(node->llink);
    gen_expression(node->rlink);
    if (isFloatType(node->llink->type))
      gen_code_i(GEQF, 0, 0);
    else
      gen_code_i(GEQI, 0, 0);
    break;
  case N_EXP_NEQ:
    gen_expression(node->llink);
    gen_expression(node->rlink);
    if (isFloatType(node->llink->type))
      gen_code_i(NEQF, 0, 0);
    else
      gen_code_i(NEQI, 0, 0);
    break;
  case N_EXP_EQL:
    gen_expression(node->llink);
    gen_expression(node->rlink);
    if (isFloatType(node->llink->type))
      gen_code_i(EQLF, 0, 0);
    else
      gen_code_i(EQLI, 0, 0);
    break;
  case N_EXP_AND:
    gen_expression(node->llink);
    gen_code_l(JPCR, 0, i = get_label());
    gen_expression(node->rlink);
    gen_label_number(i);
    break;
  case N_EXP_OR:
    gen_expression(node->llink);
    gen_code_l(JPTR, 0, i = get_label());
    gen_expression(node->rlink);
    gen_label_number(i);
    break;
  case N_EXP_ASSIGN:
    gen_expression_left(node->llink);
    gen_expression(node->rlink);
    i = node->type->size;
    if (i == 1)
      gen_code_i(STXB, 0, 0);
    else
      gen_code_i(STX, 0, i % 4 ? i / 4 + 1 : i / 4);
    break;
  default:
    gen_error(100, node->line);
    break;
  }
}

void gen_expression_left(A_NODE *node) {
  A_ID *id;
  A_TYPE *t;
  int result;
  switch (node->name) {

  case N_EXP_IDENT:
    id = node->clink;
    t = id->type;
    switch (id->kind) {
    case ID_VAR:
    case ID_PARM:
      switch (t->kind) {
      case T_ENUM:
      case T_POINTER:
      case T_STRUCT:
      case T_UNION:
        gen_code_i(LDA, id->level, id->address);
        break;
      case T_ARRAY:
        if (id->kind == ID_VAR)
          gen_code_i(LDA, id->level, id->address);
        else
          gen_code_i(LOD, id->level, id->address);
        break;
      default:
        gen_error(13, node->line, id->name);
        break;
      }
      break;
    case ID_FUNC:
      gen_code_s(ADDR, 0, id->name);
      break;
    default:
      gen_error(13, node->line, id->name);
      break;
    }
    break;
  case N_EXP_ARRAY:
    gen_expression(node->llink);
    gen_expression(node->rlink);
    // gen_code_i(CHK,0,node->llink->type->expr);
    if (node->type->size > 1) {
      gen_code_i(LITI, 0, node->type->size);
      gen_code_i(MULI, 0, 0);
    }
    gen_code_i(OFFSET, 0, 0);
    break;
  case N_EXP_STRUCT:
    gen_expression_left(node->llink);
    id = node->rlink;
    if (id->address > 0) {
      gen_code_i(LITI, 0, id->address);
      gen_code_i(OFFSET, 0, 0);
    }
    break;
  case N_EXP_ARROW:
    gen_expression(node->llink);
    id = node->rlink;
    if (id->address > 0) {
      gen_code_i(LITI, 0, id->address);
      gen_code_i(OFFSET, 0, 0);
    }
    break;
  case N_EXP_STAR:
    gen_expression(node->clink);
    break;
  case N_EXP_INT_CONST:
  case N_EXP_FLOAT_CONST:
  case N_EXP_CHAR_CONST:
  case N_EXP_STRING_LITERAL:
  case N_EXP_FUNCTION_CALL:
  case N_EXP_POST_INC:
  case N_EXP_POST_DEC:
  case N_EXP_PRE_INC:
  case N_EXP_PRE_DEC:
  case N_EXP_NOT:
  case N_EXP_MINUS:
  case N_EXP_SIZE_EXP:
  case N_EXP_SIZE_TYPE:
  case N_EXP_CAST:
  case N_EXP_MUL:
  case N_EXP_DIV:
  case N_EXP_MOD:
  case N_EXP_ADD:
  case N_EXP_SUB:
  case N_EXP_LSS:
  case N_EXP_GTR:
  case N_EXP_LEQ:
  case N_EXP_GEQ:
  case N_EXP_NEQ:
  case N_EXP_EQL:
  case N_EXP_AMP:
  case N_EXP_AND:
  case N_EXP_OR:
  case N_EXP_ASSIGN:
    gen_error(12, node->line);
    break;
  default:
    gen_error(100, node->line);
    break;
  }
}

void gen_arg_expression(A_NODE *node) {
  A_NODE *n;
  switch (node->name) {
  case N_ARG_LIST:
    gen_expression(node->llink);
    gen_arg_expression(node->rlink);
    break;
  case N_ARG_LIST_NIL:
    break;
  default:
    gen_error(100, node->line);
    break;
  }
}

int get_label() {
  label_no++;
  return (label_no);
}

void gen_statement(A_NODE *node, int cont_label, int break_label, A_SWITCH sw[],
                   int *sn) {
  A_NODE *n;
  int i, l1, l2, l3;
  switch (node->name) {
  case N_STMT_LABEL_CASE:
    if (sw)
      gen_switch_label(sw, sn, SW_VALUE, NODE_TO_INT(node->llink), node->line);
    else
      gen_error(21, node->line);
    gen_statement(node->rlink, cont_label, break_label, sw, sn);
    break;
  case N_STMT_LABEL_DEFAULT:
    if (sw)
      gen_switch_label(sw, sn, SW_DEFAULT, 0, node->line);
    else
      gen_error(20, node->line);
    gen_statement(node->clink, cont_label, break_label, sw, sn);
    break;
  case N_STMT_COMPOUND:
    if (node->llink)
      gen_declaration_list(node->llink);
    gen_statement_list(node->rlink, cont_label, break_label, sw, sn);
    break;
  case N_STMT_EMPTY:
    break;
  case N_STMT_EXPRESSION:
    n = node->clink;
    gen_expression(n);
    i = n->type->size;
    if (i)
      gen_code_i(POP, 0, i % 4 ? i / 4 + 1 : i / 4);
    break;
  case N_STMT_IF:
    gen_expression(node->llink);
    gen_code_l(JPC, 0, l1 = get_label());
    gen_statement(node->rlink, cont_label, break_label, sw, sn);
    gen_label_number(l1);
    break;
  case N_STMT_IF_ELSE:
    gen_expression(node->llink);
    gen_code_l(JPC, 0, l1 = get_label());
    gen_statement(node->clink, cont_label, break_label, sw, sn);
    gen_code_l(JMP, 0, l2 = get_label());
    gen_label_number(l1);
    gen_statement(node->rlink, cont_label, break_label, sw, sn);
    gen_label_number(l2);
    break;
  case N_STMT_SWITCH: {
    A_SWITCH switch_table[SWITCH_TABLE_SIZE];
    int switch_no = 0;
    l1 = get_label();
    l2 = get_label();
    l3 = l2;

    n = node->llink;
    gen_code_i(LDA, 0, switch_addr);
    if (n->name == N_EXP_IDENT && n->type == char_type) {
      /* A reused stack word may contain bytes outside the char object. */
      gen_expression_left(n);
      gen_code_i(LDIB, 0, 0);
    } else
      gen_expression(n);
    gen_code_i(STO, 0, 1);
    gen_code_l(JMP, 0, l1);
    gen_statement(node->rlink, cont_label, l2, switch_table, &switch_no);
    gen_code_l(JMP, 0, l2);

    gen_label_number(l1);
    for (i = 1; i <= switch_no; i++) {
      if (switch_table[i].kind == SW_VALUE) {
        gen_code_i(LOD, 0, switch_addr);
        gen_code_i(LITI, 0, switch_table[i].val);
        gen_code_i(EQLI, 0, 0);
        gen_code_l(JPT, 0, switch_table[i].label);
      } else
        l3 = switch_table[i].label;
    }
    gen_code_l(JMP, 0, l3);
    gen_label_number(l2);
    break;
  }
  case N_STMT_WHILE:
    l3 = get_label();
    gen_label_number(l1 = get_label());
    gen_expression(node->llink);
    gen_code_l(JPC, 0, l2 = get_label());
    gen_statement(node->rlink, l3, l2, sw, sn);
    gen_label_number(l3);
    gen_code_l(JMP, 0, l1);
    gen_label_number(l2);
    break;
  case N_STMT_DO:
    l3 = get_label();
    l2 = get_label();
    gen_label_number(l1 = get_label());
    gen_statement(node->llink, l2, l3, sw, sn);
    gen_label_number(l2);
    gen_expression(node->rlink);
    gen_code_l(JPT, 0, l1);
    gen_label_number(l3);
    break;
  case N_STMT_FOR:
    n = node->llink;
    l3 = get_label();
    if (n->llink) {
      gen_expression(n->llink);
      i = n->llink->type->size;
      if (i)
        gen_code_i(POP, 0, i % 4 ? i / 4 + 1 : i / 4);
    }
    gen_label_number(l1 = get_label());
    l2 = get_label();
    if (n->clink) {
      gen_expression(n->clink);
      gen_code_l(JPC, 0, l2);
    }
    gen_statement(node->rlink, l3, l2, sw, sn);
    gen_label_number(l3);
    if (n->rlink) {
      gen_expression(n->rlink);
      i = n->rlink->type->size;
      if (i)
        gen_code_i(POP, 0, i % 4 ? i / 4 + 1 : i / 4);
    }
    gen_code_l(JMP, 0, l1);
    gen_label_number(l2);
    break;
  case N_STMT_CONTINUE:
    if (cont_label)
      gen_code_l(JMP, 0, cont_label);
    else
      gen_error(22, node->line);
    break;
  case N_STMT_BREAK:
    if (break_label)
      gen_code_l(JMP, 0, break_label);
    else
      gen_error(23, node->line);
    break;
  case N_STMT_RETURN:
    n = node->clink;
    if (n) {
      i = n->type->size;
      if (i % 4)
        i = i / 4 * 4 + 4;
      gen_code_i(LDA, 1, -i);
      gen_expression(n);
      gen_code_i(STO, 0, i / 4);
    }
    gen_code_i(RET, 0, 0);
    break;
  default:
    gen_error(100, node->line);
    break;
  }
}

void gen_statement_list(A_NODE *node, int cont_label, int break_label,
                        A_SWITCH sw[], int *sn) {
  switch (node->name) {
  case N_STMT_LIST:
    gen_statement(node->llink, cont_label, break_label, sw, sn);
    gen_statement_list(node->rlink, cont_label, break_label, sw, sn);
    break;
  case N_STMT_LIST_NIL:
    break;
  default:
    gen_error(100, node->line);
    break;
  }
}

void gen_declaration_list(A_ID *id) {
  while (id) {
    gen_declaration(id);
    id = id->link;
  }
}

void gen_declaration(A_ID *id) {
  int i;
  A_NODE *node;
  switch (id->kind) {
  case ID_VAR:
    if (id->init)
      if (id->level == 0)
        gen_initializer_global(id->init, id->type, id->address);
      else
        gen_initializer_local(id->init, id->type, id->address);
    break;
  case ID_FUNC:
    if (id->type->expr) {
      gen_label_name(id->name);
      gen_code_i(INT, 0, id->type->local_var_size);
      gen_statement(id->type->expr, 0, 0, 0, 0);
      gen_code_i(RET, 0, 0);
    }
    break;
  case ID_PARM:
  case ID_TYPE:
  case ID_ENUM:
  case ID_STRUCT:
  case ID_FIELD:
  case ID_ENUM_LITERAL:
  case ID_NULL:
    break;
  default:
    gen_error(100, id->line);
    break;
  }
}

void gen_error(int i, int ll, char *s) {
  gen_err++;
  printf("*** error at line %d: ", ll);

  switch (i) {
  case 11:
    printf("illegal identifier in expression \n");
    break;
  case 12:
    printf("illegal l-value expression \n");
    break;
  case 13:
    printf("identifier %s not l-value expression \n", s);
    break;
  case 20:
    printf("illegal default label in switch statement \n");
    break;
  case 21:
    printf("illegal case label in switch statement \n");
    break;
  case 22:
    printf("no destination for continue statement \n");
    break;
  case 23:
    printf("no destination for break statement \n");
    break;
  case 24:
    printf("not implemented %s for code generation\n", s);
    break;
  case 25:
    printf("duplicate case label\n");
    break;
  case 26:
    printf("duplicate default label\n");
    break;
  case 27:
    printf("too many switch labels\n");
    break;
  case 100:
    printf("fatal compiler error during code generation\n");
    break;
  default:
    printf("unknown \n");
    break;
  }
}

static void gen_switch_label(A_SWITCH sw[], int *sn, SW_KIND kind, int val,
                             int line) {
  int i;
  for (i = 1; i <= *sn; i++) {
    if (sw[i].kind == kind && (kind == SW_DEFAULT || sw[i].val == val)) {
      gen_error(kind == SW_DEFAULT ? 26 : 25, line, NULL);
      return;
    }
  }
  if (*sn >= SWITCH_TABLE_SIZE - 1) {
    gen_error(27, line, NULL);
    return;
  }
  *sn = *sn + 1;
  sw[*sn].kind = kind;
  sw[*sn].val = val;
  sw[*sn].label = get_label();
  gen_label_number(sw[*sn].label);
}

void gen_code_i(OPCODE op, int l, int a) {
  fprintf(fout, "\t%9s   %d, %d\n", opcode_name[op], l, a);
}

void gen_code_f(OPCODE op, int l, float a) {
  fprintf(fout, "\t%9s   %d, %f\n", opcode_name[op], l, a);
}

void gen_code_s(OPCODE op, int l, char *a) {
  fprintf(fout, "\t%9s   %d, %s\n", opcode_name[op], l, a);
}

void gen_code_l(OPCODE op, int l, int a) {
  fprintf(fout, "\t%9s   %d, L%d\n", opcode_name[op], l, a);
}

void gen_label_number(int i) { fprintf(fout, "L%d:\n", i); }

void gen_label_name(char *s) { fprintf(fout, "%s:\n", s); }

static BOOLEAN initializer_constant(A_NODE *node, double *value);

static BOOLEAN initializer_number(A_TYPE *t, double n, double *value) {
  if (isFloatType(t)) {
    if (!(n >= -FLT_MAX && n <= FLT_MAX))
      return FALSE;
    *value = (float)n;
  } else {
    if (!(n > (double)INT_MIN - 1 && n < (double)INT_MAX + 1))
      return FALSE;
    *value = (int)n;
  }
  return TRUE;
}

static BOOLEAN initializer_address(A_NODE *node, double *value) {
  A_ID *id;
  double base, index;

  switch (node->name) {
  case N_EXP_IDENT:
    id = (A_ID *)node->clink;
    if (id->kind != ID_VAR || id->level != 0)
      return FALSE;
    *value = id->address;
    return TRUE;
  case N_EXP_ARRAY:
    if (!initializer_constant(node->llink, &base) ||
        !initializer_constant(node->rlink, &index))
      return FALSE;
    return initializer_number(int_type, base + index * node->type->size, value);
  case N_EXP_STRUCT:
    if (!initializer_address(node->llink, &base))
      return FALSE;
    id = (A_ID *)node->rlink;
    return initializer_number(int_type, base + id->address, value);
  case N_EXP_STAR:
    return initializer_constant(node->clink, value);
  default:
    return FALSE;
  }
}

static BOOLEAN initializer_binary(A_NODE *node, double *value) {
  double left, right, result;

  if (!initializer_constant(node->llink, &left))
    return FALSE;
  if ((node->name == N_EXP_AND && left == 0) ||
      (node->name == N_EXP_OR && left != 0)) {
    *value = left != 0;
    return TRUE;
  }
  if (!initializer_constant(node->rlink, &right))
    return FALSE;

  if (node->type->kind == T_POINTER) {
    if (node->llink->type->kind == T_POINTER)
      right *= node->llink->type->element_type->size;
    else
      left *= node->rlink->type->element_type->size;
  }
  switch (node->name) {
  case N_EXP_ADD: result = left + right; break;
  case N_EXP_SUB:
    if (node->rlink->type->kind == T_POINTER)
      return FALSE;
    result = left - right;
    break;
  case N_EXP_MUL: result = left * right; break;
  case N_EXP_DIV:
  case N_EXP_MOD:
    if (right == 0 || (!isFloatType(node->type) && left == INT_MIN && right == -1))
      return FALSE;
    result = node->name == N_EXP_DIV ? left / right : (int)left % (int)right;
    break;
  case N_EXP_LSHIFT:
  case N_EXP_RSHIFT:
    if (right < 0 || right >= 32)
      return FALSE;
    if (node->name == N_EXP_LSHIFT) {
      if (left < 0 || left > (INT_MAX >> (int)right))
        return FALSE;
      result = (int)left << (int)right;
    } else
      result = (int)left >> (int)right;
    break;
  case N_EXP_LSS: result = left < right; break;
  case N_EXP_GTR: result = left > right; break;
  case N_EXP_LEQ: result = left <= right; break;
  case N_EXP_GEQ: result = left >= right; break;
  case N_EXP_NEQ: result = left != right; break;
  case N_EXP_EQL: result = left == right; break;
  case N_EXP_AND:
  case N_EXP_OR: result = right != 0; break;
  default:
    return FALSE;
  }
  return initializer_number(node->type, result, value);
}

/* Initializer expressions have already been normalized by semantic analysis. */
static BOOLEAN initializer_constant(A_NODE *node, double *value) {
  A_ID *id;
  int index;

  if (!node || !node->type)
    return FALSE;
  switch (node->name) {
  case N_EXP_INT_CONST:
  case N_EXP_CHAR_CONST:
  case N_EXP_SIZE_EXP:
  case N_EXP_SIZE_TYPE:
    *value = NODE_TO_INT(node->clink);
    return TRUE;
  case N_EXP_FLOAT_CONST:
  case N_EXP_STRING_LITERAL:
    index = NODE_TO_INT(node->clink);
    if (index < 1 || index > literal_no)
      return FALSE;
    if (node->name == N_EXP_STRING_LITERAL) {
      *value = literal_table[index].addr;
      return TRUE;
    }
    return initializer_number(float_type, literal_table[index].value.f, value);
  case N_EXP_IDENT:
    id = (A_ID *)node->clink;
    if (id->kind == ID_ENUM_LITERAL) {
      *value = NODE_TO_INT(id->init);
      return TRUE;
    }
    return isArrayType(node->type) && initializer_address(node, value);
  case N_EXP_AMP:
    return initializer_address(node->clink, value);
  case N_EXP_PLUS:
    return initializer_constant(node->clink, value);
  case N_EXP_MINUS:
    if (!initializer_constant(node->clink, value))
      return FALSE;
    return initializer_number(node->type, -*value, value);
  case N_EXP_NOT:
    if (!initializer_constant(node->clink, value))
      return FALSE;
    *value = *value == 0;
    return TRUE;
  case N_EXP_CAST:
    if (!initializer_constant(node->rlink, value) ||
        !initializer_number(node->type, *value, value))
      return FALSE;
    if (node->type == char_type)
      *value = (char)(int)*value;
    return TRUE;
  case N_EXP_ADD:
  case N_EXP_SUB:
  case N_EXP_MUL:
  case N_EXP_DIV:
  case N_EXP_MOD:
  case N_EXP_LSHIFT:
  case N_EXP_RSHIFT:
  case N_EXP_LSS:
  case N_EXP_GTR:
  case N_EXP_LEQ:
  case N_EXP_GEQ:
  case N_EXP_NEQ:
  case N_EXP_EQL:
  case N_EXP_AND:
  case N_EXP_OR:
    return initializer_binary(node, value);
  default:
    return FALSE;
  }
}

static void gen_global_initializer_value(A_NODE *node, A_TYPE *t, int addr) {
  double value;

  if (!initializer_constant(node, &value) || !initializer_number(t, value, &value)) {
    gen_error(24, node->line, "global initializer constant");
    return;
  }
  if (isFloatType(t)) {
    float f = (float)value;
    if (signbit(f)) {
      int word;
      /* The VM lexer accepts a sign on integer tokens only. */
      memcpy(&word, &f, sizeof word);
      fprintf(fout, ".global_word %d %d\n", addr, word);
    } else {
      /* Fixed decimal notation also preserves small values without exponents. */
      char text[96];
      char *end;
      snprintf(text, sizeof text, "%.50f", f);
      end = text + strlen(text) - 1;
      while (*end == '0' && end[-1] != '.')
        *end-- = '\0';
      fprintf(fout, ".global_word %d %s\n", addr, text);
    }
  } else if (t->size == 1)
    fprintf(fout, ".global_byte %d %d\n", addr, (unsigned char)(int)value);
  else
    fprintf(fout, ".global_word %d %d\n", addr, (int)value);
}

static void gen_initializer(A_NODE *node, A_TYPE *t, int addr, BOOLEAN global) {
  int i, count, line = node ? node->line : t->line;
  A_TYPE *element;
  A_ID *field;

  /* Unspecified global data is zero before the loader reads the directives. */
  if (global && !node)
    return;
  if (t->kind == T_ARRAY || t->kind == T_STRUCT) {
    if (node && node->name != N_INIT_LIST) {
      gen_error(24, line, "aggregate initializer");
      return;
    }
    if (t->kind == T_ARRAY) {
      element = t->element_type;
      count = NODE_TO_INT(t->expr);
      /* Semantic analysis permits a flat list of innermost array elements. */
      if (node && node->llink->name == N_INIT_LIST_ONE && isArrayType(element)) {
        while (isArrayType(element))
          element = element->element_type;
        count = t->size / element->size;
      }
      for (i = 0; i < count; i++) {
        if (node && node->name == N_INIT_LIST) {
          gen_initializer(node->llink, element, addr + i * element->size, global);
          node = node->rlink;
        } else
          gen_initializer(NULL, element, addr + i * element->size, global);
      }
    } else {
      for (field = t->field; field; field = field->link) {
        if (node && node->name == N_INIT_LIST) {
          gen_initializer(node->llink, field->type, addr + field->address, global);
          node = node->rlink;
        } else
          gen_initializer(NULL, field->type, addr + field->address, global);
      }
    }
    if (node && node->name != N_INIT_LIST_NIL)
      gen_error(24, line, "aggregate initializer list");
    return;
  }

  while (node && node->name == N_INIT_LIST && node->rlink->name == N_INIT_LIST_NIL)
    node = node->llink;
  if ((t->kind != T_ENUM && t->kind != T_POINTER) ||
      (t->size != 1 && t->size != 4) ||
      (node && (node->name != N_INIT_LIST_ONE || !node->clink->type))) {
    gen_error(24, line, "initializer");
    return;
  }
  if (global)
    gen_global_initializer_value(node->clink, t, addr);
  else {
    gen_code_i(LDA, 1, addr);
    if (node)
      gen_expression(node->clink);
    else
      gen_code_i(LITI, 0, 0);
    if (t->size == 1)
      gen_code_i(STOB, 0, 0);
    else
      gen_code_i(STO, 0, 1);
  }
}

void gen_initializer_global(A_NODE *node, A_TYPE *t, int addr) {
  gen_initializer(node, t, addr, TRUE);
}

void gen_initializer_local(A_NODE *node, A_TYPE *t, int addr) {
  gen_initializer(node, t, addr, FALSE);
}
