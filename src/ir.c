
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ir.h"
#include "symtab.h"

Instr *code = NULL;
int code_len = 0;
static int code_cap = 0;

GlobalVar *globals = NULL;
int nglobals = 0;

FuncInfo *funcs = NULL;
int nfuncs = 0;

char **strings = NULL;
int nstrings = 0;

static int temp_count = 0;
static int label_count = 0;

/* labels for break and continue of the loops we are inside */
#define MAX_LOOPS 100
static char *break_label[MAX_LOOPS];
static char *continue_label[MAX_LOOPS];
static int loop_top = 0;

static Operand gen_expr(Node *n);
static void gen_cond(Node *n, char *ltrue, char *lfalse);
static void gen_stmt(Node *n);

/* ---------------- helpers ---------------- */

static Instr *emit(IRKind kind)
{
    Instr *in;
    if (code_len == code_cap) {
        code_cap = code_cap ? code_cap * 2 : 256;
        code = realloc(code, code_cap * sizeof(Instr));
    }
    in = &code[code_len++];
    memset(in, 0, sizeof(Instr));
    in->kind = kind;
    return in;
}

static char *new_label(void)
{
    char buf[32];
    sprintf(buf, "L%d", ++label_count);
    return strdup(buf);
}

static Operand no_operand(void)
{
    Operand o;
    memset(&o, 0, sizeof(o));
    o.kind = OPD_NONE;
    return o;
}

static Operand new_temp(int is_float)
{
    char buf[32];
    Operand o = no_operand();
    sprintf(buf, "t%d", ++temp_count);
    o.kind = OPD_TEMP;
    o.name = strdup(buf);
    o.is_float = is_float;
    return o;
}

static Operand var_operand(Symbol *s)
{
    Operand o = no_operand();
    o.kind = OPD_VAR;
    o.name = s->ir_name;
    o.is_float = (s->type.base == TY_FLOAT);
    return o;
}

static Operand int_operand(long v)
{
    Operand o = no_operand();
    o.kind = OPD_INT;
    o.ival = v;
    return o;
}

static Operand float_operand(double v)
{
    Operand o = no_operand();
    o.kind = OPD_FLOAT;
    o.fval = v;
    o.is_float = 1;
    return o;
}

static int add_string(char *s)
{
    int i;
    for (i = 0; i < nstrings; i++)
        if (strcmp(strings[i], s) == 0)
            return i;
    strings = realloc(strings, (nstrings + 1) * sizeof(char *));
    strings[nstrings] = s;
    return nstrings++;
}

static int is_float_type(Type t)
{
    return t.base == TY_FLOAT && t.size == 0;
}

/* number of 8 byte slots a variable needs */
static int slots_for(Type t)
{
    int n = 1;
    if (t.base == TY_STRUCT) {
        StructInfo *st = find_struct(t.sname);
        n = (st && st->count > 0) ? st->count : 1;
    }
    if (t.size > 0)
        n *= t.size;
    return n;
}

/* ---------------- expressions ---------------- */

static Operand gen_expr(Node *n)
{
    Operand a, b, t;
    Instr *in;
    Node *p;
    Operand args[MAX_PARAMS];
    int nargs, i;

    switch (n->kind) {
    case N_INT_LIT:
        return int_operand(n->ival);

    case N_FLOAT_LIT:
        return float_operand(n->fval);

    case N_ID:
        return var_operand(n->sym);

    case N_INDEX:
        a = gen_expr(n->left);
        t = new_temp(is_float_type(n->type));
        in = emit(IR_LOAD_ARR);
        in->dst = t;
        in->a = a;
        in->label = n->sym->ir_name;
        return t;

    case N_MEMBER:
        t = new_temp(is_float_type(n->type));
        in = emit(IR_LOAD_FIELD);
        in->dst = t;
        in->label = n->sym->ir_name;
        in->field = n->str;
        in->index = n->ival;
        return t;

    case N_CALL:
        /* work out all the arguments first, then pass them */
        nargs = 0;
        for (p = n->list; p && nargs < MAX_PARAMS; p = p->next)
            args[nargs++] = gen_expr(p);
        for (i = 0; i < nargs; i++) {
            in = emit(IR_PARAM);
            in->a = args[i];
        }
        t = no_operand();
        if (n->type.base != TY_VOID)
            t = new_temp(is_float_type(n->type));
        in = emit(IR_CALL);
        in->dst = t;
        in->label = n->name;
        in->index = nargs;
        return t;

    case N_BINOP:
        a = gen_expr(n->left);
        b = gen_expr(n->right);
        t = new_temp(is_float_type(n->type));
        in = emit(IR_BINOP);
        in->op = n->op;
        in->dst = t;
        in->a = a;
        in->b = b;
        return t;

    case N_AND:
    case N_OR:
    case N_NOT: {
        /* value of a logical expression:  t = 0, jump, t = 1 */
        char *ltrue = new_label();
        char *lend = new_label();
        t = new_temp(0);
        in = emit(IR_ASSIGN);
        in->dst = t;
        in->a = int_operand(0);
        gen_cond(n, ltrue, lend);
        emit(IR_LABEL)->label = ltrue;
        in = emit(IR_ASSIGN);
        in->dst = t;
        in->a = int_operand(1);
        emit(IR_LABEL)->label = lend;
        return t;
    }

    case N_NEG:
        a = gen_expr(n->left);
        t = new_temp(is_float_type(n->type));
        in = emit(IR_NEG);
        in->dst = t;
        in->a = a;
        return t;

    case N_CAST:
        a = gen_expr(n->left);
        if (n->vtype.base == TY_FLOAT && !a.is_float) {
            t = new_temp(1);
            in = emit(IR_ITOF);
        } else if (n->vtype.base == TY_INT && a.is_float) {
            t = new_temp(0);
            in = emit(IR_FTOI);
        } else {
            return a;       /* cast to the same type does nothing */
        }
        in->dst = t;
        in->a = a;
        return t;

    case N_ASSIGN:
        b = gen_expr(n->right);
        p = n->left;
        if (p->kind == N_ID) {
            in = emit(IR_ASSIGN);
            in->dst = var_operand(p->sym);
            in->a = b;
            return in->dst;
        } else if (p->kind == N_INDEX) {
            a = gen_expr(p->left);
            in = emit(IR_STORE_ARR);
            in->label = p->sym->ir_name;
            in->a = a;
            in->b = b;
        } else if (p->kind == N_MEMBER) {
            in = emit(IR_STORE_FIELD);
            in->label = p->sym->ir_name;
            in->field = p->str;
            in->index = p->ival;
            in->a = b;
        }
        return b;

    default:
        break;
    }
    return no_operand();
}

/* Jumping code: go to ltrue if n is true, otherwise go to lfalse. */
static void gen_cond(Node *n, char *ltrue, char *lfalse)
{
    Operand a, b;
    Instr *in;
    char *mid;

    switch (n->kind) {
    case N_AND:
        mid = new_label();
        gen_cond(n->left, mid, lfalse);         /* left false -> whole thing false */
        emit(IR_LABEL)->label = mid;
        gen_cond(n->right, ltrue, lfalse);
        return;

    case N_OR:
        mid = new_label();
        gen_cond(n->left, ltrue, mid);          /* left true -> whole thing true */
        emit(IR_LABEL)->label = mid;
        gen_cond(n->right, ltrue, lfalse);
        return;

    case N_NOT:
        gen_cond(n->left, lfalse, ltrue);       /* just swap the targets */
        return;

    case N_BINOP:
        if (is_relop(n->op)) {
            a = gen_expr(n->left);
            b = gen_expr(n->right);
            in = emit(IR_IF_GOTO);
            in->op = n->op;
            in->a = a;
            in->b = b;
            in->label = ltrue;
            emit(IR_GOTO)->label = lfalse;
            return;
        }
        break;

    default:
        break;
    }

    /* any other value: true when it is not zero */
    a = gen_expr(n);
    in = emit(IR_IF_GOTO);
    in->op = OP_NE;
    in->a = a;
    in->b = a.is_float ? float_operand(0.0) : int_operand(0);
    in->label = ltrue;
    emit(IR_GOTO)->label = lfalse;
}

/* ---------------- statements ---------------- */

static void gen_var_init(Node *d)
{
    Operand v;
    Instr *in;
    if (!d->left)
        return;
    v = gen_expr(d->left);
    in = emit(IR_ASSIGN);
    in->dst = var_operand(d->sym);
    in->a = v;
}

static void push_loop(char *brk, char *cont)
{
    if (loop_top >= MAX_LOOPS) {
        fprintf(stderr, "loops nested too deep\n");
        exit(1);
    }
    break_label[loop_top] = brk;
    continue_label[loop_top] = cont;
    loop_top++;
}

static void gen_stmt(Node *n)
{
    Node *p;
    Instr *in;
    Operand v;
    char *l1, *l2, *l3, *l4;

    if (!n)
        return;

    switch (n->kind) {
    case N_VAR_DECL:
        gen_var_init(n);
        break;

    case N_BLOCK:
        for (p = n->list; p; p = p->next)
            gen_stmt(p);
        break;

    case N_IF:
        l1 = new_label();       /* then part */
        l2 = new_label();       /* else part, or the end */
        gen_cond(n->cond, l1, l2);
        emit(IR_LABEL)->label = l1;
        gen_stmt(n->body);
        if (n->else_body) {
            l3 = new_label();   /* end */
            emit(IR_GOTO)->label = l3;
            emit(IR_LABEL)->label = l2;
            gen_stmt(n->else_body);
            emit(IR_LABEL)->label = l3;
        } else {
            emit(IR_LABEL)->label = l2;
        }
        break;

    case N_WHILE:
        l1 = new_label();       /* test */
        l2 = new_label();       /* body */
        l3 = new_label();       /* exit */
        emit(IR_LABEL)->label = l1;
        gen_cond(n->cond, l2, l3);
        emit(IR_LABEL)->label = l2;
        push_loop(l3, l1);
        gen_stmt(n->body);
        loop_top--;
        emit(IR_GOTO)->label = l1;
        emit(IR_LABEL)->label = l3;
        break;

    case N_FOR:
        if (n->init && n->init->kind == N_VAR_DECL) {
            for (p = n->init; p; p = p->next)
                gen_var_init(p);
        } else if (n->init) {
            gen_expr(n->init);
        }
        l1 = new_label();       /* test */
        l2 = new_label();       /* body */
        l3 = new_label();       /* update (target of continue) */
        l4 = new_label();       /* exit */
        emit(IR_LABEL)->label = l1;
        if (n->cond)
            gen_cond(n->cond, l2, l4);
        emit(IR_LABEL)->label = l2;
        push_loop(l4, l3);
        gen_stmt(n->body);
        loop_top--;
        emit(IR_LABEL)->label = l3;
        if (n->update)
            gen_expr(n->update);
        emit(IR_GOTO)->label = l1;
        emit(IR_LABEL)->label = l4;
        break;

    case N_RETURN:
        v = n->left ? gen_expr(n->left) : no_operand();
        in = emit(IR_RETURN);
        in->a = v;
        break;

    case N_BREAK:
        emit(IR_GOTO)->label = break_label[loop_top - 1];
        break;

    case N_CONTINUE:
        emit(IR_GOTO)->label = continue_label[loop_top - 1];
        break;

    case N_EXPR_STMT:
        gen_expr(n->left);
        break;

    case N_PRINTF: {
        Operand args[3];
        int count = 0, i;
        for (p = n->list; p && count < 3; p = p->next)
            args[count++] = gen_expr(p);
        in = emit(IR_PRINTF);
        in->index = add_string(n->str);
        in->count = count;
        for (i = 0; i < count; i++)
            in->args[i] = args[i];
        break;
    }

    default:
        break;
    }
}

/* ---------------- functions and globals ---------------- */

static void collect_locals(FuncInfo *f)
{
    Symbol *s;
    int count = 0, i = 0, pindex = 0;

    for (s = all_symbols(); s; s = s->next_all)
        if (s->func && strcmp(s->func, f->name) == 0 && s->kind != SYM_FUNC)
            count++;

    f->locals = calloc(count + 1, sizeof(LocalVar));
    f->nlocals = count;
    for (s = all_symbols(); s; s = s->next_all) {
        if (!(s->func && strcmp(s->func, f->name) == 0 && s->kind != SYM_FUNC))
            continue;
        f->locals[i].name = s->ir_name;
        f->locals[i].slots = slots_for(s->type);
        f->locals[i].is_float = is_float_type(s->type);
        f->locals[i].is_param = (s->kind == SYM_PARAM);
        f->locals[i].param_index = (s->kind == SYM_PARAM) ? pindex++ : -1;
        i++;
    }
}

static void gen_function(Node *fn)
{
    FuncInfo *f;
    Node *p;

    funcs = realloc(funcs, (nfuncs + 1) * sizeof(FuncInfo));
    f = &funcs[nfuncs++];
    memset(f, 0, sizeof(FuncInfo));
    f->name = fn->name;
    f->first_instr = code_len;
    collect_locals(f);

    emit(IR_FUNC)->label = fn->name;
    for (p = fn->body->list; p; p = p->next)
        gen_stmt(p);
    emit(IR_END_FUNC)->label = fn->name;
}

/* value of a constant initializer like 5, -3 or 2.5 */
static double const_value(Node *e)
{
    switch (e->kind) {
    case N_INT_LIT:   return e->ival;
    case N_FLOAT_LIT: return e->fval;
    case N_NEG:       return -const_value(e->left);
    case N_CAST:      return const_value(e->left);
    default:          return 0;
    }
}

static void add_global(Node *d)
{
    GlobalVar *g;
    globals = realloc(globals, (nglobals + 1) * sizeof(GlobalVar));
    g = &globals[nglobals++];
    memset(g, 0, sizeof(GlobalVar));
    g->name = d->sym->ir_name;
    g->slots = slots_for(d->vtype);
    g->is_float = is_float_type(d->vtype);
    if (d->left) {
        g->has_init = 1;
        g->fval = const_value(d->left);
        g->ival = (long)g->fval;
    }
}

void generate_ir(Node *root)
{
    Node *n;
    for (n = root->list; n; n = n->next) {
        if (n->kind == N_VAR_DECL)
            add_global(n);
        else if (n->kind == N_FUNC_DEF)
            gen_function(n);
    }
}

/* ---------------- printing ---------------- */

char *operand_str(Operand o)
{
    static char bufs[8][64];
    static int which = 0;
    char *b = bufs[which];
    which = (which + 1) % 8;

    switch (o.kind) {
    case OPD_VAR:
    case OPD_TEMP:
        strcpy(b, o.name);
        break;
    case OPD_INT:
        sprintf(b, "%ld", o.ival);
        break;
    case OPD_FLOAT:
        sprintf(b, "%g", o.fval);
        if (!strchr(b, '.') && !strchr(b, 'e') && !strchr(b, 'n') && !strchr(b, 'i'))
            strcat(b, ".0");
        break;
    default:
        strcpy(b, "");
        break;
    }
    return b;
}

void format_instr(Instr *in, char *buf)
{
    int i;
    buf[0] = '\0';
    switch (in->kind) {
    case IR_FUNC:
        sprintf(buf, "function %s:", in->label);
        break;
    case IR_END_FUNC:
        sprintf(buf, "end function %s", in->label);
        break;
    case IR_ASSIGN:
        sprintf(buf, "%s = %s", operand_str(in->dst), operand_str(in->a));
        break;
    case IR_BINOP:
        sprintf(buf, "%s = %s %s %s", operand_str(in->dst), operand_str(in->a),
               op_str(in->op), operand_str(in->b));
        break;
    case IR_NEG:
        sprintf(buf, "%s = -%s", operand_str(in->dst), operand_str(in->a));
        break;
    case IR_ITOF:
        sprintf(buf, "%s = (float) %s", operand_str(in->dst), operand_str(in->a));
        break;
    case IR_FTOI:
        sprintf(buf, "%s = (int) %s", operand_str(in->dst), operand_str(in->a));
        break;
    case IR_LOAD_ARR:
        sprintf(buf, "%s = %s[%s]", operand_str(in->dst), in->label, operand_str(in->a));
        break;
    case IR_STORE_ARR:
        sprintf(buf, "%s[%s] = %s", in->label, operand_str(in->a), operand_str(in->b));
        break;
    case IR_LOAD_FIELD:
        sprintf(buf, "%s = %s.%s", operand_str(in->dst), in->label, in->field);
        break;
    case IR_STORE_FIELD:
        sprintf(buf, "%s.%s = %s", in->label, in->field, operand_str(in->a));
        break;
    case IR_LABEL:
        sprintf(buf, "%s:", in->label);
        break;
    case IR_GOTO:
        sprintf(buf, "goto %s", in->label);
        break;
    case IR_IF_GOTO:
        sprintf(buf, "if %s %s %s goto %s", operand_str(in->a), op_str(in->op),
               operand_str(in->b), in->label);
        break;
    case IR_PARAM:
        sprintf(buf, "param %s", operand_str(in->a));
        break;
    case IR_CALL:
        if (in->dst.kind != OPD_NONE)
            sprintf(buf, "%s = call %s, %d", operand_str(in->dst), in->label, in->index);
        else
            sprintf(buf, "call %s, %d", in->label, in->index);
        break;
    case IR_RETURN:
        if (in->a.kind != OPD_NONE)
            sprintf(buf, "return %s", operand_str(in->a));
        else
            sprintf(buf, "return");
        break;
    case IR_PRINTF:
        sprintf(buf, "printf S%d", in->index);
        for (i = 0; i < in->count; i++)
            sprintf(buf + strlen(buf), ", %s", operand_str(in->args[i]));
        break;
    }
}

void print_instr(Instr *in)
{
    char buf[256];
    format_instr(in, buf);
    if (in->kind == IR_FUNC || in->kind == IR_LABEL)
        printf("%s\n", buf);
    else if (in->kind == IR_END_FUNC)
        printf("%s\n\n", buf);
    else
        printf("    %s\n", buf);
}

void print_ir(void)
{
    int i, live = 0;

    for (i = 0; i < nglobals; i++) {
        if (globals[i].slots > 1)
            printf("global %s (%d slots)\n", globals[i].name, globals[i].slots);
        else if (globals[i].has_init && globals[i].is_float)
            printf("global %s = %g\n", globals[i].name, globals[i].fval);
        else if (globals[i].has_init)
            printf("global %s = %ld\n", globals[i].name, globals[i].ival);
        else
            printf("global %s\n", globals[i].name);
    }
    for (i = 0; i < nstrings; i++)
        printf("string S%d = \"%s\"\n", i, strings[i]);
    if (nglobals || nstrings)
        printf("\n");

    for (i = 0; i < code_len; i++) {
        if (code[i].dead)
            continue;
        print_instr(&code[i]);
        if (code[i].kind != IR_FUNC && code[i].kind != IR_END_FUNC && code[i].kind != IR_LABEL)
            live++;
    }
    printf("(%d instructions)\n", live);
}
