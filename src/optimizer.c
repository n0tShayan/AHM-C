/*
 * optimizer.c
 * Phase 5: Code optimization on the three address code.
 *
 * Every function is optimized on its own. We keep running these passes
 * until nothing changes any more:
 *
 *   1. Constant folding        t1 = 4 * 5        ->  t1 = 20
 *   2. Constant propagation    x = 20; y = x + 1 ->  y = 20 + 1  (inside a basic block)
 *   3. Algebraic simplification x + 0, x * 1, x * 0, and strength reduction x * 2 -> x + x
 *   4. Copy merging            t1 = a + b; x = t1  ->  x = a + b
 *   5. Dead code elimination   temporaries / locals that are never read
 *   6. Unreachable code        code after goto or return that no label reaches
 *   7. Jump optimizations      goto to the next line, jump to a jump, if/goto pair flipping
 *   8. Unused labels
 *
 * Removed instructions are not deleted from the array, we only set "dead".
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "optimizer.h"
#include "ir.h"

/* counters printed at the end */
static int n_folded, n_propagated, n_algebraic, n_strength, n_copies;
static int n_dead, n_unreachable, n_jumps, n_labels, n_branches;

/* ------------ small helpers ------------ */

static int is_const(Operand o)
{
    return o.kind == OPD_INT || o.kind == OPD_FLOAT;
}

static int is_name(Operand o)
{
    return o.kind == OPD_VAR || o.kind == OPD_TEMP;
}

static double const_val(Operand o)
{
    return o.kind == OPD_FLOAT ? o.fval : (double)o.ival;
}

static Operand make_const(double v, int as_float)
{
    Operand o;
    memset(&o, 0, sizeof(o));
    if (as_float) {
        o.kind = OPD_FLOAT;
        o.fval = v;
        o.is_float = 1;
    } else {
        o.kind = OPD_INT;
        o.ival = (long)v;
    }
    return o;
}

static int is_global(const char *name)
{
    int i;
    for (i = 0; i < nglobals; i++)
        if (strcmp(globals[i].name, name) == 0)
            return 1;
    return 0;
}

/* operands an instruction reads. Returns how many were stored in out[] */
static int get_uses(Instr *in, Operand **out)
{
    int n = 0, i;
    switch (in->kind) {
    case IR_ASSIGN: case IR_NEG: case IR_ITOF: case IR_FTOI:
    case IR_LOAD_ARR: case IR_STORE_FIELD: case IR_PARAM: case IR_RETURN:
        out[n++] = &in->a;
        break;
    case IR_BINOP: case IR_STORE_ARR: case IR_IF_GOTO:
        out[n++] = &in->a;
        out[n++] = &in->b;
        break;
    case IR_PRINTF:
        for (i = 0; i < in->count; i++)
            out[n++] = &in->args[i];
        break;
    default:
        break;
    }
    return n;
}

/* operand an instruction writes, or NULL */
static Operand *get_def(Instr *in)
{
    switch (in->kind) {
    case IR_ASSIGN: case IR_BINOP: case IR_NEG: case IR_ITOF: case IR_FTOI:
    case IR_LOAD_ARR: case IR_LOAD_FIELD:
        return &in->dst;
    case IR_CALL:
        return in->dst.kind != OPD_NONE ? &in->dst : NULL;
    default:
        return NULL;
    }
}

/* next instruction that is not dead, or -1 */
static int next_live(int i, int end)
{
    for (i = i + 1; i <= end; i++)
        if (!code[i].dead)
            return i;
    return -1;
}

/* how many times "name" is read inside [start, end] */
static int count_uses(const char *name, int start, int end)
{
    int i, j, n, c = 0;
    Operand *u[8];
    for (i = start; i <= end; i++) {
        if (code[i].dead)
            continue;
        n = get_uses(&code[i], u);
        for (j = 0; j < n; j++)
            if (is_name(*u[j]) && strcmp(u[j]->name, name) == 0)
                c++;
    }
    return c;
}

/* ------------ pass 1-3: constants and algebra ------------ */

#define MAX_KNOWN 256
static char *known_name[MAX_KNOWN];
static Operand known_val[MAX_KNOWN];
static int nknown;

static void forget(const char *name)
{
    int i;
    for (i = 0; i < nknown; i++) {
        if (strcmp(known_name[i], name) == 0) {
            known_name[i] = known_name[nknown - 1];
            known_val[i] = known_val[nknown - 1];
            nknown--;
            return;
        }
    }
}

static void forget_globals(void)
{
    int i = 0;
    while (i < nknown) {
        if (is_global(known_name[i]))
            forget(known_name[i]);
        else
            i++;
    }
}

static Operand *find_known(const char *name)
{
    int i;
    for (i = 0; i < nknown; i++)
        if (strcmp(known_name[i], name) == 0)
            return &known_val[i];
    return NULL;
}

static int eval_relop(int op, double a, double b)
{
    switch (op) {
    case OP_LT: return a < b;
    case OP_GT: return a > b;
    case OP_LE: return a <= b;
    case OP_GE: return a >= b;
    case OP_EQ: return a == b;
    case OP_NE: return a != b;
    }
    return 0;
}

/* tries to work out "a op b" at compile time */
static int fold_binop(Instr *in, Operand *result)
{
    int as_float = in->a.is_float || in->b.is_float;
    double a = const_val(in->a), b = const_val(in->b), r;

    if (is_relop(in->op)) {
        *result = make_const(eval_relop(in->op, a, b), 0);
        return 1;
    }
    if (as_float) {
        switch (in->op) {
        case OP_ADD: r = a + b; break;
        case OP_SUB: r = a - b; break;
        case OP_MUL: r = a * b; break;
        case OP_DIV: if (b == 0) return 0; r = a / b; break;
        default: return 0;
        }
        *result = make_const(r, 1);
    } else {
        long x = in->a.ival, y = in->b.ival, v;
        switch (in->op) {
        case OP_ADD: v = x + y; break;
        case OP_SUB: v = x - y; break;
        case OP_MUL: v = x * y; break;
        case OP_DIV: if (y == 0) return 0; v = x / y; break;     /* leave x/0 for run time */
        case OP_MOD: if (y == 0) return 0; v = x % y; break;
        default: return 0;
        }
        *result = make_const(v, 0);
    }
    return 1;
}

static void to_assign(Instr *in, Operand value)
{
    in->kind = IR_ASSIGN;
    in->a = value;
    memset(&in->b, 0, sizeof(Operand));
}

/* algebraic identities on int operations */
static int simplify(Instr *in)
{
    Operand a = in->a, b = in->b;

    if (in->kind != IR_BINOP || in->dst.is_float || is_relop(in->op))
        return 0;

    if ((in->op == OP_ADD || in->op == OP_SUB) && b.kind == OPD_INT && b.ival == 0) {
        to_assign(in, a);                       /* x + 0, x - 0 */
        return 1;
    }
    if (in->op == OP_ADD && a.kind == OPD_INT && a.ival == 0) {
        to_assign(in, b);                       /* 0 + x */
        return 1;
    }
    if ((in->op == OP_MUL || in->op == OP_DIV) && b.kind == OPD_INT && b.ival == 1) {
        to_assign(in, a);                       /* x * 1, x / 1 */
        return 1;
    }
    if (in->op == OP_MUL && a.kind == OPD_INT && a.ival == 1) {
        to_assign(in, b);                       /* 1 * x */
        return 1;
    }
    if (in->op == OP_MUL && ((a.kind == OPD_INT && a.ival == 0) ||
                             (b.kind == OPD_INT && b.ival == 0))) {
        to_assign(in, make_const(0, 0));        /* x * 0 */
        return 1;
    }
    if (in->op == OP_MUL && b.kind == OPD_INT && b.ival == 2 && is_name(a)) {
        in->op = OP_ADD;                        /* x * 2  ->  x + x */
        in->b = a;
        n_strength++;
        return 0;
    }
    return 0;
}

static int constant_pass(int start, int end)
{
    int i, j, n, changed = 0;
    Operand *u[8], *d, *k, value;
    Instr *in;

    nknown = 0;
    for (i = start; i <= end; i++) {
        in = &code[i];
        if (in->dead)
            continue;

        /* a label starts a new basic block, we can't trust what we knew */
        if (in->kind == IR_LABEL || in->kind == IR_FUNC) {
            nknown = 0;
            continue;
        }

        /* replace variables whose value is known */
        n = get_uses(in, u);
        for (j = 0; j < n; j++) {
            if (is_name(*u[j]) && (k = find_known(u[j]->name)) != NULL) {
                *u[j] = *k;
                n_propagated++;
                changed = 1;
            }
        }

        /* fold */
        if (in->kind == IR_BINOP && is_const(in->a) && is_const(in->b)) {
            if (fold_binop(in, &value)) {
                to_assign(in, value);
                n_folded++;
                changed = 1;
            }
        } else if (in->kind == IR_NEG && is_const(in->a)) {
            to_assign(in, make_const(-const_val(in->a), in->a.is_float));
            n_folded++;
            changed = 1;
        } else if (in->kind == IR_ITOF && is_const(in->a)) {
            to_assign(in, make_const(const_val(in->a), 1));
            n_folded++;
            changed = 1;
        } else if (in->kind == IR_FTOI && is_const(in->a)) {
            to_assign(in, make_const((double)(long)const_val(in->a), 0));
            n_folded++;
            changed = 1;
        } else if (in->kind == IR_IF_GOTO && is_const(in->a) && is_const(in->b)) {
            /* condition known at compile time */
            if (eval_relop(in->op, const_val(in->a), const_val(in->b)))
                in->kind = IR_GOTO;
            else
                in->dead = 1;
            n_branches++;
            changed = 1;
            nknown = 0;
            continue;
        } else if (simplify(in)) {
            n_algebraic++;
            changed = 1;
        }

        /* remember new constant values */
        d = get_def(in);
        if (d && is_name(*d)) {
            forget(d->name);
            if (in->kind == IR_ASSIGN && is_const(in->a) && nknown < MAX_KNOWN) {
                known_name[nknown] = d->name;
                known_val[nknown] = in->a;
                known_val[nknown].is_float = d->is_float;
                nknown++;
            }
        }

        if (in->kind == IR_CALL)
            forget_globals();       /* the called function may change globals */
        if (in->kind == IR_GOTO || in->kind == IR_IF_GOTO || in->kind == IR_RETURN)
            nknown = 0;             /* end of basic block */
    }
    return changed;
}

/* ------------ pass 4: copy merging ------------ */

/* t1 = a + b      becomes      x = a + b
   x = t1                                          (if t1 is not used anywhere else) */
static int copy_pass(int start, int end)
{
    int i, j, changed = 0;
    Operand *d;

    for (i = start; i <= end; i++) {
        if (code[i].dead)
            continue;

        /* x = x does nothing */
        if (code[i].kind == IR_ASSIGN && is_name(code[i].a) &&
            strcmp(code[i].a.name, code[i].dst.name) == 0) {
            code[i].dead = 1;
            n_copies++;
            changed = 1;
            continue;
        }

        d = get_def(&code[i]);
        if (!d || d->kind != OPD_TEMP)
            continue;
        j = next_live(i, end);
        if (j < 0 || code[j].kind != IR_ASSIGN)
            continue;
        if (code[j].a.kind != OPD_TEMP || strcmp(code[j].a.name, d->name) != 0)
            continue;
        if (count_uses(d->name, start, end) != 1)
            continue;
        *d = code[j].dst;
        code[j].dead = 1;
        n_copies++;
        changed = 1;
    }
    return changed;
}

/* ------------ pass 5: dead code ------------ */

/* name of a local scalar we are allowed to remove stores to */
static int removable(Operand *d, FuncInfo *f)
{
    int i;
    if (d->kind == OPD_TEMP)
        return 1;
    if (d->kind != OPD_VAR || is_global(d->name))
        return 0;
    for (i = 0; i < f->nlocals; i++)
        if (strcmp(f->locals[i].name, d->name) == 0)
            return f->locals[i].slots == 1;
    return 0;
}

static int dead_code_pass(int start, int end, FuncInfo *f)
{
    int i, changed = 0;
    Operand *d;

    for (i = start; i <= end; i++) {
        if (code[i].dead)
            continue;
        d = get_def(&code[i]);
        if (!d || !removable(d, f))
            continue;
        if (count_uses(d->name, start, end) > 0)
            continue;
        if (code[i].kind == IR_CALL) {
            /* keep the call, it may print something, just drop the result */
            memset(&code[i].dst, 0, sizeof(Operand));
        } else {
            code[i].dead = 1;
        }
        n_dead++;
        changed = 1;
    }
    return changed;
}

/* ------------ pass 6: unreachable code ------------ */

static int unreachable_pass(int start, int end)
{
    int i, changed = 0, skipping = 0;

    for (i = start; i <= end; i++) {
        if (code[i].dead)
            continue;
        if (code[i].kind == IR_LABEL || code[i].kind == IR_END_FUNC) {
            skipping = 0;
            continue;
        }
        if (skipping) {
            code[i].dead = 1;
            n_unreachable++;
            changed = 1;
            continue;
        }
        if (code[i].kind == IR_GOTO || code[i].kind == IR_RETURN)
            skipping = 1;
    }
    return changed;
}

/* ------------ pass 7: jumps ------------ */

static int find_label(const char *name, int start, int end)
{
    int i;
    for (i = start; i <= end; i++)
        if (!code[i].dead && code[i].kind == IR_LABEL && strcmp(code[i].label, name) == 0)
            return i;
    return -1;
}

static int invert_relop(int op)
{
    switch (op) {
    case OP_LT: return OP_GE;
    case OP_GE: return OP_LT;
    case OP_GT: return OP_LE;
    case OP_LE: return OP_GT;
    case OP_EQ: return OP_NE;
    case OP_NE: return OP_EQ;
    }
    return op;
}

static int jump_pass(int start, int end)
{
    int i, j, k, t, hops, changed = 0;

    for (i = start; i <= end; i++) {
        Instr *in = &code[i];
        if (in->dead || (in->kind != IR_GOTO && in->kind != IR_IF_GOTO))
            continue;

        /* jump to a jump:  goto L1 ... L1: goto L2   ->  goto L2 */
        for (hops = 0; hops < 10; hops++) {
            t = find_label(in->label, start, end);
            if (t < 0)
                break;
            k = next_live(t, end);
            while (k >= 0 && code[k].kind == IR_LABEL)
                k = next_live(k, end);
            if (k < 0 || code[k].kind != IR_GOTO || strcmp(code[k].label, in->label) == 0)
                break;
            in->label = code[k].label;
            n_jumps++;
            changed = 1;
        }

        /* jump to the very next line does nothing */
        j = next_live(i, end);
        while (j >= 0 && code[j].kind == IR_LABEL) {
            if (strcmp(code[j].label, in->label) == 0) {
                in->dead = 1;
                n_jumps++;
                changed = 1;
                break;
            }
            j = next_live(j, end);
        }
        if (in->dead)
            continue;

        /*   if a < b goto L1          if a >= b goto L2
             goto L2           ->      L1:
             L1:                                              */
        if (in->kind == IR_IF_GOTO) {
            j = next_live(i, end);
            if (j < 0 || code[j].kind != IR_GOTO)
                continue;
            k = next_live(j, end);
            if (k < 0 || code[k].kind != IR_LABEL || strcmp(code[k].label, in->label) != 0)
                continue;
            in->op = invert_relop(in->op);
            in->label = code[j].label;
            code[j].dead = 1;
            n_jumps++;
            changed = 1;
        }
    }
    return changed;
}

/* ------------ pass 8: labels nobody jumps to ------------ */

static int label_pass(int start, int end)
{
    int i, j, used, changed = 0;

    for (i = start; i <= end; i++) {
        if (code[i].dead || code[i].kind != IR_LABEL)
            continue;
        used = 0;
        for (j = start; j <= end && !used; j++) {
            if (code[j].dead)
                continue;
            if ((code[j].kind == IR_GOTO || code[j].kind == IR_IF_GOTO) &&
                strcmp(code[j].label, code[i].label) == 0)
                used = 1;
        }
        if (!used) {
            code[i].dead = 1;
            n_labels++;
            changed = 1;
        }
    }
    return changed;
}

/* ------------ driver ------------ */

void optimize_ir(void)
{
    int f, start, end, changed, rounds;

    for (f = 0; f < nfuncs; f++) {
        start = funcs[f].first_instr;
        end = start;
        while (code[end].kind != IR_END_FUNC)
            end++;

        rounds = 0;
        do {
            changed = 0;
            changed |= constant_pass(start, end);
            changed |= copy_pass(start, end);
            changed |= dead_code_pass(start, end, &funcs[f]);
            changed |= unreachable_pass(start, end);
            changed |= jump_pass(start, end);
            changed |= label_pass(start, end);
            rounds++;
        } while (changed && rounds < 50);
    }
}

void print_opt_stats(void)
{
    printf("Optimization summary:\n");
    printf("  constant folding          : %d\n", n_folded);
    printf("  constant propagation      : %d\n", n_propagated);
    printf("  algebraic simplification  : %d\n", n_algebraic);
    printf("  strength reduction        : %d\n", n_strength);
    printf("  copies merged             : %d\n", n_copies);
    printf("  dead instructions removed : %d\n", n_dead);
    printf("  unreachable code removed  : %d\n", n_unreachable);
    printf("  constant branches removed : %d\n", n_branches);
    printf("  jumps simplified          : %d\n", n_jumps);
    printf("  unused labels removed     : %d\n", n_labels);
}
