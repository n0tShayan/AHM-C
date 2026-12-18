/*
 * semantic.c
 * Phase 3: Semantic analysis.
 *
 * We walk the syntax tree once. For every identifier we find its symbol,
 * for every expression we work out its type, and where an int is used in a
 * float place we add a cast node (type coercion, like Lab 11).
 *
 * Checks done here:
 *   - variable / function used before it is declared
 *   - same name declared twice in one scope
 *   - wrong number or type of function arguments
 *   - return type does not match the function
 *   - array used without index, index that is not int, constant index out of range
 *   - unknown struct type or struct member
 *   - break / continue outside a loop
 *   - % used with float, void used as a value, assignment to an array, etc.
 *   - printf format does not match the arguments
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include "semantic.h"
#include "symtab.h"

int semantic_errors = 0;
int semantic_warnings = 0;

static Symbol *cur_func = NULL;   /* function we are inside */
static int loop_depth = 0;        /* > 0 when inside a loop */
static int saw_return = 0;        /* did the current function have a return */

static void check_stmt(Node *n);
static Type check_expr(Node *n);

static void error(int line, const char *fmt, ...)
{
    va_list ap;
    printf("Semantic error (line %d): ", line);
    va_start(ap, fmt);
    vprintf(fmt, ap);
    va_end(ap);
    printf("\n");
    semantic_errors++;
}

static void warning(int line, const char *fmt, ...)
{
    va_list ap;
    printf("Warning (line %d): ", line);
    va_start(ap, fmt);
    vprintf(fmt, ap);
    va_end(ap);
    printf("\n");
    semantic_warnings++;
}

static Type error_type(void)
{
    return make_type(TY_ERROR, NULL, 0);
}

/* int or float, and not an array */
static int is_number(Type t)
{
    return (t.base == TY_INT || t.base == TY_FLOAT) && t.size == 0;
}

/* Makes expression e fit into type "target".
   int -> float is done silently, float -> int gives a warning,
   anything else is an error. Returns the node that should be used in
   place of e (a new cast node, or e itself). */
static Node *coerce(Node *e, Type target, const char *where)
{
    Node *c;
    Type from = e->type;

    if (from.base == TY_ERROR || target.base == TY_ERROR)
        return e;
    if (same_type(from, target))
        return e;

    if (is_number(from) && is_number(target)) {
        if (from.base == TY_FLOAT && target.base == TY_INT)
            warning(e->line, "float converted to int in %s, value may be cut", where);
        c = new_node(N_CAST, e->line);
        c->vtype = target;
        c->type = target;
        c->left = e;
        c->next = e->next;      /* keep the node's place if it is in a list */
        e->next = NULL;
        return c;
    }

    error(e->line, "cannot convert %s to %s in %s", type_str(from), type_str(target), where);
    return e;
}

/* ---------------- declarations ---------------- */

static int valid_var_type(Type t, int line, const char *name)
{
    if (t.base == TY_VOID) {
        error(line, "variable '%s' cannot have type void", name);
        return 0;
    }
    if (t.base == TY_STRUCT && find_struct(t.sname) == NULL) {
        error(line, "struct %s is not defined", t.sname);
        return 0;
    }
    return 1;
}

static int is_constant(Node *e)
{
    if (e->kind == N_INT_LIT || e->kind == N_FLOAT_LIT)
        return 1;
    if (e->kind == N_NEG)
        return is_constant(e->left);
    return 0;
}

static void check_var_decl(Node *n)
{
    Symbol *old = lookup_current(n->name);
    char *fname = cur_func ? cur_func->name : NULL;

    if (old) {
        error(n->line, "'%s' is already declared in this scope (line %d)", n->name, old->line);
        return;
    }
    if (!valid_var_type(n->vtype, n->line, n->name))
        n->vtype = error_type();

    n->sym = insert_symbol(n->name, SYM_VAR, n->vtype, n->line, fname);

    if (n->left) {
        if (n->vtype.size > 0 || n->vtype.base == TY_STRUCT) {
            error(n->line, "'%s' cannot be given a value when declared (array or struct)", n->name);
            return;
        }
        if (cur_func == NULL && !is_constant(n->left)) {
            error(n->line, "global variable '%s' must be given a constant value", n->name);
            return;
        }
        check_expr(n->left);
        n->left = coerce(n->left, n->vtype, "initialization");
    }
}

static void check_struct_def(Node *n)
{
    StructInfo *st;
    Node *m;

    if (find_struct(n->name)) {
        error(n->line, "struct %s is defined twice", n->name);
        return;
    }
    st = add_struct(n->name);
    for (m = n->list; m; m = m->next) {
        if (!is_number(m->vtype)) {
            error(m->line, "struct member '%s' must be int or float", m->name);
            continue;
        }
        if (member_index(st, m->name) >= 0) {
            error(m->line, "member '%s' appears twice in struct %s", m->name, n->name);
            continue;
        }
        if (st->count >= MAX_MEMBERS) {
            error(m->line, "too many members in struct %s", n->name);
            break;
        }
        st->member_names[st->count] = m->name;
        st->member_types[st->count] = m->vtype;
        st->count++;
    }
}

static void check_func_def(Node *n)
{
    Symbol *f;
    Node *p, *item;

    if (lookup_current(n->name)) {
        error(n->line, "'%s' is already declared", n->name);
        return;
    }
    if (n->vtype.base == TY_STRUCT) {
        error(n->line, "function '%s' cannot return a struct", n->name);
        n->vtype = error_type();
    }

    /* the function is added before its body is checked so recursion works */
    f = insert_symbol(n->name, SYM_FUNC, n->vtype, n->line, NULL);
    n->sym = f;
    for (p = n->list; p; p = p->next) {
        if (f->param_count >= MAX_PARAMS) {
            error(n->line, "too many parameters in '%s'", n->name);
            break;
        }
        f->param_types[f->param_count++] = p->vtype;
    }

    cur_func = f;
    saw_return = 0;
    enter_scope();

    for (p = n->list; p; p = p->next) {
        if (!is_number(p->vtype)) {
            error(p->line, "parameter '%s' must be int or float", p->name);
            p->vtype = error_type();
        }
        if (lookup_current(p->name)) {
            error(p->line, "parameter '%s' appears twice", p->name);
            continue;
        }
        p->sym = insert_symbol(p->name, SYM_PARAM, p->vtype, p->line, n->name);
    }

    /* parameters and the outer block of the body share one scope, like in C */
    for (item = n->body->list; item; item = item->next)
        check_stmt(item);

    if (n->vtype.base != TY_VOID && n->vtype.base != TY_ERROR && !saw_return)
        warning(n->line, "function '%s' does not return a value", n->name);

    exit_scope();
    cur_func = NULL;
}

/* ---------------- printf ---------------- */

/* Reads the format string and fills want[] with TY_INT or TY_FLOAT for
   every % conversion. Returns how many were found, or -1 if a
   conversion we do not support is used. */
static int read_format(const char *fmt, BaseType want[], int max)
{
    int count = 0;
    const char *p = fmt;

    while (*p) {
        if (*p != '%') {
            p++;
            continue;
        }
        p++;
        if (*p == '%') {            /* "%%" prints a percent sign */
            p++;
            continue;
        }
        while (*p && strchr("-+ 0#", *p)) p++;        /* flags */
        while (*p >= '0' && *p <= '9') p++;           /* width */
        if (*p == '.') {                              /* precision */
            p++;
            while (*p >= '0' && *p <= '9') p++;
        }
        if (*p == 'l') p++;                           /* %lf, %ld */
        if (*p == 'd' || *p == 'i' || *p == 'c' || *p == 'x' || *p == 'u') {
            if (count < max) want[count] = TY_INT;
        } else if (*p == 'f' || *p == 'e' || *p == 'g') {
            if (count < max) want[count] = TY_FLOAT;
        } else {
            return -1;
        }
        count++;
        p++;
    }
    return count;
}

static void check_printf(Node *n)
{
    BaseType want[8];
    int count, i, nargs = count_nodes(n->list);
    Node **pp;

    for (pp = &n->list; *pp; pp = &(*pp)->next)
        check_expr(*pp);

    if (nargs > 3) {
        error(n->line, "printf can take at most 3 values in AHM-C");
        return;
    }
    count = read_format(n->str, want, 8);
    if (count < 0) {
        error(n->line, "printf format uses a conversion that is not supported (use %%d or %%f)");
        return;
    }
    if (count != nargs) {
        error(n->line, "printf format expects %d value(s) but %d given", count, nargs);
        return;
    }

    i = 0;
    for (pp = &n->list; *pp; pp = &(*pp)->next, i++) {
        Node *arg = *pp;
        if (arg->type.base == TY_ERROR)
            continue;
        if (!is_number(arg->type)) {
            error(arg->line, "printf value %d has type %s, only int and float can be printed",
                  i + 1, type_str(arg->type));
            continue;
        }
        if (arg->type.base != want[i]) {
            warning(arg->line, "printf value %d is %s but the format wants %s, converting it",
                    i + 1, type_str(arg->type), want[i] == TY_INT ? "int" : "float");
            *pp = coerce(arg, make_type(want[i], NULL, 0), "printf");
        }
    }
}

/* ---------------- statements ---------------- */

static void check_condition(Node *cond, const char *stmt_name)
{
    Type t;
    if (!cond)
        return;
    t = check_expr(cond);
    if (t.base != TY_ERROR && !is_number(t))
        error(cond->line, "condition of %s must be a number, not %s", stmt_name, type_str(t));
}

static void check_stmt(Node *n)
{
    Node *p;
    Type t;

    if (!n)
        return;

    switch (n->kind) {
    case N_VAR_DECL:
        check_var_decl(n);
        break;

    case N_BLOCK:
        enter_scope();
        for (p = n->list; p; p = p->next)
            check_stmt(p);
        exit_scope();
        break;

    case N_IF:
        check_condition(n->cond, "if");
        check_stmt(n->body);
        check_stmt(n->else_body);
        break;

    case N_WHILE:
        check_condition(n->cond, "while");
        loop_depth++;
        check_stmt(n->body);
        loop_depth--;
        break;

    case N_FOR:
        enter_scope();      /* for "for (int i = 0; ...)" */
        if (n->init && n->init->kind == N_VAR_DECL) {
            for (p = n->init; p; p = p->next)
                check_var_decl(p);
        } else if (n->init) {
            check_expr(n->init);
        }
        check_condition(n->cond, "for");
        if (n->update)
            check_expr(n->update);
        loop_depth++;
        check_stmt(n->body);
        loop_depth--;
        exit_scope();
        break;

    case N_RETURN:
        saw_return = 1;
        if (!cur_func)
            break;
        if (n->left) {
            t = check_expr(n->left);
            if (cur_func->type.base == TY_VOID)
                error(n->line, "void function '%s' cannot return a value", cur_func->name);
            else if (t.base != TY_ERROR)
                n->left = coerce(n->left, cur_func->type, "return");
        } else if (cur_func->type.base != TY_VOID && cur_func->type.base != TY_ERROR) {
            error(n->line, "function '%s' must return a %s value",
                  cur_func->name, type_str(cur_func->type));
        }
        break;

    case N_BREAK:
        if (loop_depth == 0)
            error(n->line, "break is not inside a loop");
        break;

    case N_CONTINUE:
        if (loop_depth == 0)
            error(n->line, "continue is not inside a loop");
        break;

    case N_EXPR_STMT:
        check_expr(n->left);
        break;

    case N_PRINTF:
        check_printf(n);
        break;

    case N_EMPTY:
        break;

    default:
        error(n->line, "unexpected statement");
        break;
    }
}

/* ---------------- expressions ---------------- */

static Type check_expr(Node *n)
{
    Symbol *s;
    Type lt, rt, result;
    StructInfo *st;
    Node **pp;
    int i, nargs;

    result = error_type();

    switch (n->kind) {
    case N_INT_LIT:
        result = make_type(TY_INT, NULL, 0);
        break;

    case N_FLOAT_LIT:
        result = make_type(TY_FLOAT, NULL, 0);
        break;

    case N_ID:
        s = lookup(n->name);
        if (!s) {
            error(n->line, "'%s' is not declared", n->name);
            break;
        }
        if (s->kind == SYM_FUNC) {
            error(n->line, "'%s' is a function, not a variable", n->name);
            break;
        }
        n->sym = s;
        result = s->type;
        break;

    case N_INDEX:
        s = lookup(n->name);
        lt = check_expr(n->left);
        if (!s) {
            error(n->line, "'%s' is not declared", n->name);
            break;
        }
        if (s->kind == SYM_FUNC || s->type.size == 0) {
            error(n->line, "'%s' is not an array", n->name);
            break;
        }
        n->sym = s;
        if (lt.base != TY_ERROR && !(lt.base == TY_INT && lt.size == 0))
            error(n->line, "array index must be an int, not %s", type_str(lt));
        if (n->left->kind == N_INT_LIT &&
            (n->left->ival < 0 || n->left->ival >= s->type.size))
            error(n->line, "index %d is out of range for '%s' (size %d)",
                  n->left->ival, n->name, s->type.size);
        result = s->type;
        result.size = 0;            /* one element */
        break;

    case N_MEMBER:
        s = lookup(n->name);
        if (!s) {
            error(n->line, "'%s' is not declared", n->name);
            break;
        }
        if (s->kind == SYM_FUNC || s->type.base != TY_STRUCT || s->type.size > 0) {
            error(n->line, "'%s' is not a struct variable", n->name);
            break;
        }
        st = find_struct(s->type.sname);
        if (!st)
            break;      /* already reported at the declaration */
        i = member_index(st, n->str);
        if (i < 0) {
            error(n->line, "struct %s has no member named '%s'", st->name, n->str);
            break;
        }
        n->sym = s;
        n->ival = i;    /* member position, used by the IR generator */
        result = st->member_types[i];
        break;

    case N_CALL:
        s = lookup(n->name);
        for (pp = &n->list; *pp; pp = &(*pp)->next)
            check_expr(*pp);
        if (!s) {
            error(n->line, "function '%s' is not declared", n->name);
            break;
        }
        if (s->kind != SYM_FUNC) {
            error(n->line, "'%s' is not a function", n->name);
            break;
        }
        n->sym = s;
        nargs = count_nodes(n->list);
        if (nargs != s->param_count) {
            error(n->line, "function '%s' expects %d argument(s) but %d given",
                  n->name, s->param_count, nargs);
        } else {
            i = 0;
            for (pp = &n->list; *pp; pp = &(*pp)->next, i++)
                *pp = coerce(*pp, s->param_types[i], "function argument");
        }
        result = s->type;
        break;

    case N_BINOP:
        lt = check_expr(n->left);
        rt = check_expr(n->right);
        if (lt.base == TY_ERROR || rt.base == TY_ERROR)
            break;
        if (!is_number(lt) || !is_number(rt)) {
            error(n->line, "invalid operands to '%s' (%s and %s)",
                  op_str(n->op), type_str(lt), type_str(rt));
            break;
        }
        if (n->op == OP_MOD && (lt.base != TY_INT || rt.base != TY_INT)) {
            error(n->line, "operator %% needs int operands");
            break;
        }
        /* if one side is float the other side is converted to float */
        if (lt.base == TY_FLOAT || rt.base == TY_FLOAT) {
            Type f = make_type(TY_FLOAT, NULL, 0);
            n->left = coerce(n->left, f, "expression");
            n->right = coerce(n->right, f, "expression");
            result = f;
        } else {
            result = make_type(TY_INT, NULL, 0);
        }
        if (is_relop(n->op))
            result = make_type(TY_INT, NULL, 0);    /* comparisons give 0 or 1 */
        break;

    case N_AND:
    case N_OR:
        lt = check_expr(n->left);
        rt = check_expr(n->right);
        if (lt.base == TY_ERROR || rt.base == TY_ERROR)
            break;
        if (!is_number(lt) || !is_number(rt)) {
            error(n->line, "invalid operands to '%s'", n->kind == N_AND ? "&&" : "||");
            break;
        }
        result = make_type(TY_INT, NULL, 0);
        break;

    case N_NOT:
        lt = check_expr(n->left);
        if (lt.base == TY_ERROR)
            break;
        if (!is_number(lt)) {
            error(n->line, "invalid operand to '!' (%s)", type_str(lt));
            break;
        }
        result = make_type(TY_INT, NULL, 0);
        break;

    case N_NEG:
        lt = check_expr(n->left);
        if (lt.base == TY_ERROR)
            break;
        if (!is_number(lt)) {
            error(n->line, "invalid operand to unary '-' (%s)", type_str(lt));
            break;
        }
        result = lt;
        break;

    case N_CAST:
        lt = check_expr(n->left);
        if (lt.base == TY_ERROR)
            break;
        if (!is_number(n->vtype) || !is_number(lt)) {
            error(n->line, "cannot cast %s to %s", type_str(lt), type_str(n->vtype));
            break;
        }
        result = n->vtype;
        break;

    case N_ASSIGN:
        lt = check_expr(n->left);
        rt = check_expr(n->right);
        if (lt.base == TY_ERROR || rt.base == TY_ERROR)
            break;
        if (lt.size > 0) {
            error(n->line, "cannot assign to the whole array '%s'", n->left->name);
            break;
        }
        if (lt.base == TY_STRUCT) {
            error(n->line, "assigning a whole struct is not supported, assign the members");
            break;
        }
        if (rt.base == TY_VOID) {
            error(n->line, "void value cannot be assigned");
            break;
        }
        n->right = coerce(n->right, lt, "assignment");
        result = lt;
        break;

    default:
        error(n->line, "unexpected expression");
        break;
    }

    n->type = result;
    return result;
}

/* ---------------- program ---------------- */

void analyze_program(Node *root)
{
    Node *n;
    Symbol *m;

    for (n = root->list; n; n = n->next) {
        switch (n->kind) {
        case N_STRUCT_DEF:
            check_struct_def(n);
            break;
        case N_VAR_DECL:
            check_var_decl(n);
            break;
        case N_FUNC_DEF:
            check_func_def(n);
            break;
        default:
            break;
        }
    }

    m = lookup("main");
    if (!m || m->kind != SYM_FUNC)
        error(0, "program has no main function");
    else if (m->param_count != 0)
        error(m->line, "main should not take parameters in AHM-C");
    else if (m->type.base != TY_INT)
        warning(m->line, "main should return int");
}
