
#ifndef IR_H
#define IR_H

#include "ast.h"

/* what an operand is */
typedef enum {
    OPD_NONE,
    OPD_VAR,        /* user variable (name = IR name) */
    OPD_TEMP,       /* compiler temporary t1, t2 ... */
    OPD_INT,        /* integer constant */
    OPD_FLOAT       /* float constant */
} OperandKind;

typedef struct {
    OperandKind kind;
    char *name;
    long ival;
    double fval;
    int is_float;   /* 1 if the value is a float */
} Operand;

typedef enum {
    IR_FUNC,        /* function begins: label = name */
    IR_END_FUNC,    /* function ends */
    IR_ASSIGN,      /* dst = a */
    IR_BINOP,       /* dst = a op b       (op can also be a comparison) */
    IR_NEG,         /* dst = -a */
    IR_ITOF,        /* dst = (float) a */
    IR_FTOI,        /* dst = (int) a */
    IR_LOAD_ARR,    /* dst = array[a]      label = array name */
    IR_STORE_ARR,   /* array[a] = b        label = array name */
    IR_LOAD_FIELD,  /* dst = var.field     label = var, field = member, index = position */
    IR_STORE_FIELD, /* var.field = a */
    IR_LABEL,       /* label: */
    IR_GOTO,        /* goto label */
    IR_IF_GOTO,     /* if a op b goto label */
    IR_PARAM,       /* param a */
    IR_CALL,        /* dst = call label, count   (dst can be empty) */
    IR_RETURN,      /* return a   (a can be empty) */
    IR_PRINTF       /* printf string #index, args[0..count-1] */
} IRKind;

typedef struct {
    IRKind kind;
    int op;             /* operator for IR_BINOP / IR_IF_GOTO */
    Operand dst, a, b;
    char *label;        /* jump target, function name, array name or struct variable */
    char *field;        /* member name for field access */
    int index;          /* member position / string number / parameter count */
    int count;          /* number of printf arguments */
    Operand args[3];    /* printf arguments */
    int dead;           /* set by the optimizer when the instruction is removed */
} Instr;

/* variables a function owns, needed for stack layout in code generation */
typedef struct {
    char *name;         /* IR name */
    int slots;          /* how many 8 byte slots (arrays/structs use more) */
    int is_param;
    int param_index;
    int is_float;
} LocalVar;

typedef struct {
    char *name;
    int slots;
    int is_float;
    int has_init;
    long ival;
    double fval;
} GlobalVar;

typedef struct {
    char *name;
    int first_instr;    /* index of its IR_FUNC instruction */
    int nlocals;
    LocalVar *locals;
} FuncInfo;

/* the whole IR program */
extern Instr *code;
extern int code_len;

extern GlobalVar *globals;
extern int nglobals;

extern FuncInfo *funcs;
extern int nfuncs;

extern char **strings;      /* printf format strings */
extern int nstrings;

void generate_ir(Node *root);
void print_ir(void);
void print_instr(Instr *in);
void format_instr(Instr *in, char *buf);
char *operand_str(Operand o);

#endif
