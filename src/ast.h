/*
 * ast.h
 * Abstract syntax tree used by all phases of the AHM-C compiler.
 * The parser (parser.y) builds the tree, the semantic analyzer checks it
 * and fills in types, and the IR generator walks it to make three address code.
 */
#ifndef AST_H
#define AST_H

/* ---------- types ---------- */

typedef enum {
    TY_INT,
    TY_FLOAT,
    TY_VOID,
    TY_STRUCT,
    TY_ERROR        /* used after a semantic error so we don't report it twice */
} BaseType;

typedef struct {
    BaseType base;
    char *sname;    /* struct name when base == TY_STRUCT */
    int size;       /* array size, 0 means "not an array" */
} Type;

Type make_type(BaseType base, char *sname, int size);
const char *type_str(Type t);          /* e.g. "int", "float[10]", "struct Point" */
int same_type(Type a, Type b);

/* ---------- node kinds ---------- */

typedef enum {
    /* top level */
    N_PROGRAM,      /* list = global items */
    N_STRUCT_DEF,   /* name, list = members (N_VAR_DECL) */
    N_FUNC_DEF,     /* name, vtype = return type, list = params, body */
    N_PARAM,        /* name, vtype */
    N_VAR_DECL,     /* name, vtype, left = initial value (can be NULL) */

    /* statements */
    N_BLOCK,        /* list = statements / declarations */
    N_IF,           /* cond, body, else_body */
    N_WHILE,        /* cond, body */
    N_FOR,          /* init, cond, update, body */
    N_RETURN,       /* left = value (can be NULL) */
    N_BREAK,
    N_CONTINUE,
    N_EXPR_STMT,    /* left = expression */
    N_PRINTF,       /* str = format, list = arguments */
    N_EMPTY,        /* just ';' */

    /* expressions */
    N_ASSIGN,       /* left = target, right = value */
    N_BINOP,        /* op, left, right   (+ - * / % < <= > >= == !=) */
    N_AND,          /* left && right */
    N_OR,           /* left || right */
    N_NOT,          /* !left */
    N_NEG,          /* -left */
    N_CAST,         /* vtype = target type, left = expression */
    N_INT_LIT,      /* ival */
    N_FLOAT_LIT,    /* fval */
    N_ID,           /* name */
    N_INDEX,        /* name = array name, left = index expression */
    N_MEMBER,       /* name = struct variable, str = field name */
    N_CALL          /* name = function name, list = arguments */
} NodeKind;

/* operator codes for N_BINOP (two character ones get their own code) */
enum {
    OP_ADD = '+', OP_SUB = '-', OP_MUL = '*', OP_DIV = '/', OP_MOD = '%',
    OP_LT = '<', OP_GT = '>',
    OP_LE = 256, OP_GE, OP_EQ, OP_NE
};

const char *op_str(int op);
int is_relop(int op);

struct Symbol;

typedef struct Node {
    NodeKind kind;
    int line;

    /* leaf values / names */
    char *name;
    char *str;
    int ival;
    double fval;
    int op;

    /* declared type for declarations, functions and casts */
    Type vtype;

    /* children (which ones are used depends on kind, see the list above) */
    struct Node *left, *right;
    struct Node *cond, *body, *else_body, *init, *update;
    struct Node *list;      /* first item of a child list */
    struct Node *next;      /* next sibling in a list */

    /* filled in by the semantic analyzer */
    Type type;              /* type of an expression */
    struct Symbol *sym;     /* symbol an identifier refers to */
} Node;

Node *new_node(NodeKind kind, int line);
Node *append_node(Node *list, Node *item);   /* adds item at the end of list */
int count_nodes(Node *list);

void print_ast(Node *n, int depth);

#endif
