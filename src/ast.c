/*
 * ast.c
 * Helper functions for building and printing the syntax tree.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

Type make_type(BaseType base, char *sname, int size)
{
    Type t;
    t.base = base;
    t.sname = sname;
    t.size = size;
    return t;
}

/* returns a printable name for a type. We rotate between a few buffers so
   that it can be used twice in the same printf call. */
const char *type_str(Type t)
{
    static char bufs[4][64];
    static int which = 0;
    char *b = bufs[which];
    which = (which + 1) % 4;

    switch (t.base) {
    case TY_INT:    strcpy(b, "int"); break;
    case TY_FLOAT:  strcpy(b, "float"); break;
    case TY_VOID:   strcpy(b, "void"); break;
    case TY_STRUCT: sprintf(b, "struct %s", t.sname); break;
    default:        strcpy(b, "<error>"); break;
    }
    if (t.size > 0)
        sprintf(b + strlen(b), "[%d]", t.size);
    return b;
}

int same_type(Type a, Type b)
{
    if (a.base != b.base || a.size != b.size)
        return 0;
    if (a.base == TY_STRUCT)
        return strcmp(a.sname, b.sname) == 0;
    return 1;
}

const char *op_str(int op)
{
    switch (op) {
    case OP_ADD: return "+";
    case OP_SUB: return "-";
    case OP_MUL: return "*";
    case OP_DIV: return "/";
    case OP_MOD: return "%";
    case OP_LT:  return "<";
    case OP_GT:  return ">";
    case OP_LE:  return "<=";
    case OP_GE:  return ">=";
    case OP_EQ:  return "==";
    case OP_NE:  return "!=";
    }
    return "?";
}

int is_relop(int op)
{
    return op == OP_LT || op == OP_GT || op == OP_LE ||
           op == OP_GE || op == OP_EQ || op == OP_NE;
}

Node *new_node(NodeKind kind, int line)
{
    Node *n = calloc(1, sizeof(Node));
    if (!n) {
        fprintf(stderr, "out of memory\n");
        exit(1);
    }
    n->kind = kind;
    n->line = line;
    n->type = make_type(TY_VOID, NULL, 0);
    return n;
}

Node *append_node(Node *list, Node *item)
{
    Node *p;
    if (list == NULL)
        return item;
    p = list;
    while (p->next)
        p = p->next;
    p->next = item;
    return list;
}

int count_nodes(Node *list)
{
    int c = 0;
    while (list) {
        c++;
        list = list->next;
    }
    return c;
}

/* ---------------- printing ---------------- */

static void indent(int depth)
{
    int i;
    for (i = 0; i < depth; i++)
        printf("|  ");
}

static void print_list(Node *list, int depth)
{
    while (list) {
        print_ast(list, depth);
        list = list->next;
    }
}

/* small helper so we can print a labelled child like "cond:" */
static void print_child(const char *label, Node *n, int depth)
{
    if (!n)
        return;
    indent(depth);
    printf("%s\n", label);
    print_ast(n, depth + 1);
}

void print_ast(Node *n, int depth)
{
    Node *p;
    if (!n)
        return;
    indent(depth);

    switch (n->kind) {
    case N_PROGRAM:
        printf("Program\n");
        print_list(n->list, depth + 1);
        break;
    case N_STRUCT_DEF:
        printf("StructDef %s\n", n->name);
        print_list(n->list, depth + 1);
        break;
    case N_FUNC_DEF:
        printf("Function %s %s(", type_str(n->vtype), n->name);
        for (p = n->list; p; p = p->next)
            printf("%s %s%s", type_str(p->vtype), p->name, p->next ? ", " : "");
        printf(")\n");
        print_ast(n->body, depth + 1);
        break;
    case N_PARAM:
        printf("Param %s %s\n", type_str(n->vtype), n->name);
        break;
    case N_VAR_DECL:
        printf("VarDecl %s %s\n", type_str(n->vtype), n->name);
        print_child("init:", n->left, depth + 1);
        break;
    case N_BLOCK:
        printf("Block\n");
        print_list(n->list, depth + 1);
        break;
    case N_IF:
        printf("If\n");
        print_child("cond:", n->cond, depth + 1);
        print_child("then:", n->body, depth + 1);
        print_child("else:", n->else_body, depth + 1);
        break;
    case N_WHILE:
        printf("While\n");
        print_child("cond:", n->cond, depth + 1);
        print_child("body:", n->body, depth + 1);
        break;
    case N_FOR:
        printf("For\n");
        if (n->init && n->init->kind == N_VAR_DECL) {
            /* "for (int i = 0; ...)" can declare more than one variable */
            indent(depth + 1);
            printf("init:\n");
            print_list(n->init, depth + 2);
        } else {
            print_child("init:", n->init, depth + 1);
        }
        print_child("cond:", n->cond, depth + 1);
        print_child("update:", n->update, depth + 1);
        print_child("body:", n->body, depth + 1);
        break;
    case N_RETURN:
        printf("Return\n");
        print_ast(n->left, depth + 1);
        break;
    case N_BREAK:
        printf("Break\n");
        break;
    case N_CONTINUE:
        printf("Continue\n");
        break;
    case N_EXPR_STMT:
        printf("ExprStmt\n");
        print_ast(n->left, depth + 1);
        break;
    case N_PRINTF:
        printf("Printf \"%s\"\n", n->str);
        print_list(n->list, depth + 1);
        break;
    case N_EMPTY:
        printf("EmptyStmt\n");
        break;
    case N_ASSIGN:
        printf("Assign =\n");
        print_ast(n->left, depth + 1);
        print_ast(n->right, depth + 1);
        break;
    case N_BINOP:
        printf("BinOp %s\n", op_str(n->op));
        print_ast(n->left, depth + 1);
        print_ast(n->right, depth + 1);
        break;
    case N_AND:
        printf("And &&\n");
        print_ast(n->left, depth + 1);
        print_ast(n->right, depth + 1);
        break;
    case N_OR:
        printf("Or ||\n");
        print_ast(n->left, depth + 1);
        print_ast(n->right, depth + 1);
        break;
    case N_NOT:
        printf("Not !\n");
        print_ast(n->left, depth + 1);
        break;
    case N_NEG:
        printf("Negate -\n");
        print_ast(n->left, depth + 1);
        break;
    case N_CAST:
        printf("Cast (%s)\n", type_str(n->vtype));
        print_ast(n->left, depth + 1);
        break;
    case N_INT_LIT:
        printf("Int %d\n", n->ival);
        break;
    case N_FLOAT_LIT:
        printf("Float %g\n", n->fval);
        break;
    case N_ID:
        printf("Id %s\n", n->name);
        break;
    case N_INDEX:
        printf("Index %s[]\n", n->name);
        print_ast(n->left, depth + 1);
        break;
    case N_MEMBER:
        printf("Member %s.%s\n", n->name, n->str);
        break;
    case N_CALL:
        printf("Call %s\n", n->name);
        print_list(n->list, depth + 1);
        break;
    }
}
