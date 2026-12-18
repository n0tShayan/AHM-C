
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "codegen.h"
#include "ir.h"

static FILE *out;
static int target;

/* stack slots of the current function */
typedef struct {
    char *name;
    int offset;     /* from %rbp, for arrays/structs this is the first element */
} Slot;

#define MAX_SLOTS 2048
static Slot slots[MAX_SLOTS];
static int nslots;
static int frame_size;

/* parameters waiting for the next call */
static Operand pending[64];
static int npending;

/* ------------ slots ------------ */

static int find_slot(const char *name)
{
    int i;
    for (i = 0; i < nslots; i++)
        if (strcmp(slots[i].name, name) == 0)
            return i;
    return -1;
}

static void add_slot(char *name, int offset)
{
    if (nslots >= MAX_SLOTS) {
        fprintf(stderr, "function has too many variables\n");
        exit(1);
    }
    slots[nslots].name = name;
    slots[nslots].offset = offset;
    nslots++;
}

/* gives every parameter, local and temporary of function f a place
   on the stack and works out how big the frame is */
static void layout_frame(FuncInfo *f, int start, int end)
{
    int i, used = 0;
    Instr *in;

    nslots = 0;
    for (i = 0; i < f->nlocals; i++) {
        LocalVar *v = &f->locals[i];
        if (v->is_param) {
            add_slot(v->name, 16 + 8 * v->param_index);
        } else {
            used += v->slots;
            add_slot(v->name, -8 * used);   /* lowest address = element 0 */
        }
    }

    /* temporaries are found by looking at what the code writes */
    for (i = start; i <= end; i++) {
        in = &code[i];
        if (in->dead)
            continue;
        if (in->dst.kind == OPD_TEMP && find_slot(in->dst.name) < 0) {
            used++;
            add_slot(in->dst.name, -8 * used);
        }
    }

    frame_size = 8 * used;
    if (frame_size % 16 != 0)
        frame_size += 8;        /* keep %rsp 16 byte aligned for calls */
}

/* ------------ loading and storing ------------ */

/* long long because long is only 32 bits on Windows */
static long long float_bits(double d)
{
    long long bits;
    memcpy(&bits, &d, sizeof(bits));
    return bits;
}

/* memory address of a variable, as text, e.g. "-16(%rbp)" or "gv_x(%rip)" */
static const char *mem(const char *name, int extra)
{
    static char buf[4][96];
    static int which = 0;
    char *b = buf[which];
    int s = find_slot(name);
    which = (which + 1) % 4;

    if (s >= 0)
        sprintf(b, "%d(%%rbp)", slots[s].offset + extra);
    else if (extra)
        sprintf(b, "gv_%s+%d(%%rip)", name, extra);
    else
        sprintf(b, "gv_%s(%%rip)", name);
    return b;
}

static void load(Operand o, const char *reg)
{
    long v;
    switch (o.kind) {
    case OPD_INT:
        v = o.ival;
        if (v >= -2147483647L && v <= 2147483647L)
            fprintf(out, "    movq    $%ld, %s\n", v, reg);
        else
            fprintf(out, "    movabsq $%ld, %s\n", v, reg);
        break;
    case OPD_FLOAT:
        fprintf(out, "    movabsq $%lld, %s      # %g\n", float_bits(o.fval), reg, o.fval);
        break;
    case OPD_VAR:
    case OPD_TEMP:
        fprintf(out, "    movq    %s, %s\n", mem(o.name, 0), reg);
        break;
    default:
        fprintf(out, "    movq    $0, %s\n", reg);
        break;
    }
}

static void store(const char *reg, Operand o)
{
    if (o.kind == OPD_VAR || o.kind == OPD_TEMP)
        fprintf(out, "    movq    %s, %s\n", reg, mem(o.name, 0));
}

/* puts the address of array element 0 into reg */
static void array_base(const char *name, const char *reg)
{
    fprintf(out, "    leaq    %s, %s\n", mem(name, 0), reg);
}

/* ------------ instructions ------------ */

static const char *int_set(int op)
{
    switch (op) {
    case OP_LT: return "setl";
    case OP_GT: return "setg";
    case OP_LE: return "setle";
    case OP_GE: return "setge";
    case OP_EQ: return "sete";
    default:    return "setne";
    }
}

static const char *float_set(int op)
{
    /* ucomisd sets the flags like an unsigned compare */
    switch (op) {
    case OP_LT: return "setb";
    case OP_GT: return "seta";
    case OP_LE: return "setbe";
    case OP_GE: return "setae";
    case OP_EQ: return "sete";
    default:    return "setne";
    }
}

static const char *int_jump(int op)
{
    switch (op) {
    case OP_LT: return "jl";
    case OP_GT: return "jg";
    case OP_LE: return "jle";
    case OP_GE: return "jge";
    case OP_EQ: return "je";
    default:    return "jne";
    }
}

static const char *float_jump(int op)
{
    switch (op) {
    case OP_LT: return "jb";
    case OP_GT: return "ja";
    case OP_LE: return "jbe";
    case OP_GE: return "jae";
    case OP_EQ: return "je";
    default:    return "jne";
    }
}

static void gen_binop(Instr *in)
{
    int is_float = in->a.is_float || in->b.is_float;

    load(in->a, "%rax");
    load(in->b, "%rcx");

    if (is_float) {
        fprintf(out, "    movq    %%rax, %%xmm0\n");
        fprintf(out, "    movq    %%rcx, %%xmm1\n");
        if (is_relop(in->op)) {
            fprintf(out, "    ucomisd %%xmm1, %%xmm0\n");
            fprintf(out, "    %-7s %%al\n", float_set(in->op));
            fprintf(out, "    movzbq  %%al, %%rax\n");
        } else {
            const char *ins = in->op == OP_ADD ? "addsd" :
                              in->op == OP_SUB ? "subsd" :
                              in->op == OP_MUL ? "mulsd" : "divsd";
            fprintf(out, "    %-7s %%xmm1, %%xmm0\n", ins);
            fprintf(out, "    movq    %%xmm0, %%rax\n");
        }
    } else {
        switch (in->op) {
        case OP_ADD: fprintf(out, "    addq    %%rcx, %%rax\n"); break;
        case OP_SUB: fprintf(out, "    subq    %%rcx, %%rax\n"); break;
        case OP_MUL: fprintf(out, "    imulq   %%rcx, %%rax\n"); break;
        case OP_DIV:
            fprintf(out, "    cqto\n");
            fprintf(out, "    idivq   %%rcx\n");
            break;
        case OP_MOD:
            fprintf(out, "    cqto\n");
            fprintf(out, "    idivq   %%rcx\n");
            fprintf(out, "    movq    %%rdx, %%rax\n");   /* remainder is in rdx */
            break;
        default:    /* comparison */
            fprintf(out, "    cmpq    %%rcx, %%rax\n");
            fprintf(out, "    %-7s %%al\n", int_set(in->op));
            fprintf(out, "    movzbq  %%al, %%rax\n");
            break;
        }
    }
    store("%rax", in->dst);
}

static void gen_if_goto(Instr *in)
{
    load(in->a, "%rax");
    load(in->b, "%rcx");
    if (in->a.is_float || in->b.is_float) {
        fprintf(out, "    movq    %%rax, %%xmm0\n");
        fprintf(out, "    movq    %%rcx, %%xmm1\n");
        fprintf(out, "    ucomisd %%xmm1, %%xmm0\n");
        fprintf(out, "    %-7s .%s\n", float_jump(in->op), in->label);
    } else {
        fprintf(out, "    cmpq    %%rcx, %%rax\n");
        fprintf(out, "    %-7s .%s\n", int_jump(in->op), in->label);
    }
}

/* call to one of our own functions: arguments are pushed right to left */
static void gen_call(Instr *in)
{
    int i, n = npending;
    int pad = (n % 2 == 1) ? 8 : 0;     /* keep the stack 16 byte aligned */

    if (pad)
        fprintf(out, "    subq    $8, %%rsp\n");
    for (i = n - 1; i >= 0; i--) {
        load(pending[i], "%rax");
        fprintf(out, "    pushq   %%rax\n");
    }
    fprintf(out, "    call    %s\n", in->label);
    if (n > 0 || pad)
        fprintf(out, "    addq    $%d, %%rsp\n", 8 * n + pad);
    store("%rax", in->dst);
    npending = 0;
}

/* printf uses the real C calling convention, which is different on
   Windows and Linux */
static void gen_printf(Instr *in)
{
    int i;
    if (target == TARGET_WINDOWS) {
        /* Windows x64: rcx, rdx, r8, r9. Floats also go in xmm1..xmm3 */
        static const char *ireg[] = { "%rdx", "%r8", "%r9" };
        static const char *freg[] = { "%xmm1", "%xmm2", "%xmm3" };
        for (i = 0; i < in->count; i++) {
            load(in->args[i], ireg[i]);
            if (in->args[i].is_float)
                fprintf(out, "    movq    %s, %s\n", ireg[i], freg[i]);
        }
        fprintf(out, "    leaq    .LC%d(%%rip), %%rcx\n", in->index);
        fprintf(out, "    subq    $32, %%rsp\n");      /* shadow space */
        fprintf(out, "    call    printf\n");
        fprintf(out, "    addq    $32, %%rsp\n");
    } else {
        /* System V: ints in rsi, rdx, rcx; floats in xmm0.. and %al = float count */
        static const char *ireg[] = { "%rsi", "%rdx", "%rcx" };
        static const char *freg[] = { "%xmm0", "%xmm1", "%xmm2" };
        int ni = 0, nf = 0;
        for (i = 0; i < in->count; i++) {
            if (in->args[i].is_float) {
                load(in->args[i], "%rax");
                fprintf(out, "    movq    %%rax, %s\n", freg[nf++]);
            } else {
                load(in->args[i], ireg[ni++]);
            }
        }
        fprintf(out, "    leaq    .LC%d(%%rip), %%rdi\n", in->index);
        fprintf(out, "    movl    $%d, %%eax\n", nf);
        fprintf(out, "    call    printf@PLT\n");
    }
}

static void gen_instr(Instr *in)
{
    char text[256];

    if (in->kind != IR_FUNC && in->kind != IR_END_FUNC && in->kind != IR_LABEL) {
        format_instr(in, text);
        fprintf(out, "    # %s\n", text);
    }

    switch (in->kind) {
    case IR_LABEL:
        fprintf(out, ".%s:\n", in->label);
        break;

    case IR_ASSIGN:
        load(in->a, "%rax");
        store("%rax", in->dst);
        break;

    case IR_BINOP:
        gen_binop(in);
        break;

    case IR_NEG:
        load(in->a, "%rax");
        if (in->a.is_float) {
            /* flip the sign bit of the double */
            fprintf(out, "    movabsq $-9223372036854775808, %%rcx\n");
            fprintf(out, "    xorq    %%rcx, %%rax\n");
        } else {
            fprintf(out, "    negq    %%rax\n");
        }
        store("%rax", in->dst);
        break;

    case IR_ITOF:
        load(in->a, "%rax");
        fprintf(out, "    cvtsi2sdq %%rax, %%xmm0\n");
        fprintf(out, "    movq    %%xmm0, %%rax\n");
        store("%rax", in->dst);
        break;

    case IR_FTOI:
        load(in->a, "%rax");
        fprintf(out, "    movq    %%rax, %%xmm0\n");
        fprintf(out, "    cvttsd2siq %%xmm0, %%rax\n");
        store("%rax", in->dst);
        break;

    case IR_LOAD_ARR:
        load(in->a, "%rcx");
        array_base(in->label, "%rdx");
        fprintf(out, "    movq    (%%rdx,%%rcx,8), %%rax\n");
        store("%rax", in->dst);
        break;

    case IR_STORE_ARR:
        load(in->b, "%rax");
        load(in->a, "%rcx");
        array_base(in->label, "%rdx");
        fprintf(out, "    movq    %%rax, (%%rdx,%%rcx,8)\n");
        break;

    case IR_LOAD_FIELD:
        fprintf(out, "    movq    %s, %%rax\n", mem(in->label, 8 * in->index));
        store("%rax", in->dst);
        break;

    case IR_STORE_FIELD:
        load(in->a, "%rax");
        fprintf(out, "    movq    %%rax, %s\n", mem(in->label, 8 * in->index));
        break;

    case IR_GOTO:
        fprintf(out, "    jmp     .%s\n", in->label);
        break;

    case IR_IF_GOTO:
        gen_if_goto(in);
        break;

    case IR_PARAM:
        if (npending < 64)
            pending[npending++] = in->a;
        break;

    case IR_CALL:
        gen_call(in);
        break;

    case IR_RETURN:
        if (in->a.kind != OPD_NONE)
            load(in->a, "%rax");
        else
            fprintf(out, "    movq    $0, %%rax\n");
        fprintf(out, "    leave\n");
        fprintf(out, "    ret\n");
        break;

    case IR_PRINTF:
        gen_printf(in);
        break;

    default:
        break;
    }
}

static void gen_function(FuncInfo *f)
{
    int start = f->first_instr, end = start, i, last = -1;

    while (code[end].kind != IR_END_FUNC)
        end++;
    layout_frame(f, start, end);
    npending = 0;

    fprintf(out, "\n    .globl  %s\n", f->name);
    fprintf(out, "%s:\n", f->name);
    fprintf(out, "    pushq   %%rbp\n");
    fprintf(out, "    movq    %%rsp, %%rbp\n");
    if (frame_size > 0)
        fprintf(out, "    subq    $%d, %%rsp\n", frame_size);

    /* show the stack layout so it is easy to follow the code */
    for (i = 0; i < nslots; i++)
        fprintf(out, "    # %-10s at %d(%%rbp)\n", slots[i].name, slots[i].offset);

    for (i = start + 1; i < end; i++) {
        if (!code[i].dead) {
            gen_instr(&code[i]);
            last = i;
        }
    }

    /* in case the function ends without a return */
    if (last < 0 || code[last].kind != IR_RETURN) {
        fprintf(out, "    movq    $0, %%rax\n");
        fprintf(out, "    leave\n");
        fprintf(out, "    ret\n");
    }
}

static void gen_data(void)
{
    int i;

    if (nglobals > 0) {
        fprintf(out, "    .data\n");
        fprintf(out, "    .p2align 3\n");
        for (i = 0; i < nglobals; i++) {
            GlobalVar *g = &globals[i];
            fprintf(out, "gv_%s:\n", g->name);
            if (g->slots > 1 || !g->has_init)
                fprintf(out, "    .zero   %d\n", 8 * g->slots);
            else if (g->is_float)
                fprintf(out, "    .double %.17g\n", g->fval);
            else
                fprintf(out, "    .quad   %ld\n", g->ival);
        }
    }

    if (nstrings > 0) {
        if (target == TARGET_WINDOWS)
            fprintf(out, "    .section .rdata,\"dr\"\n");
        else
            fprintf(out, "    .section .rodata\n");
        for (i = 0; i < nstrings; i++)
            fprintf(out, ".LC%d:\n    .asciz  \"%s\"\n", i, strings[i]);
    }
}

void generate_asm(FILE *f, int tgt)
{
    int i;
    out = f;
    target = tgt;

    fprintf(out, "# Generated by AHM-C compiler (x86-64, %s)\n",
            target == TARGET_WINDOWS ? "Windows" : "Linux");
    fprintf(out, "# build: gcc file.s -o program\n\n");

    gen_data();

    fprintf(out, "\n    .text\n");
    for (i = 0; i < nfuncs; i++)
        gen_function(&funcs[i]);

    if (target == TARGET_LINUX)
        fprintf(out, "\n    .section .note.GNU-stack,\"\",@progbits\n");
}
