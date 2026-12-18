/*
 * symtab.c
 * Scoped symbol table and struct table.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symtab.h"

#define MAX_DEPTH 100

static Symbol *scopes[MAX_DEPTH];   /* scopes[i] = first symbol of scope i */
static int depth = 0;               /* index of the innermost scope */

static Symbol *all_head = NULL, *all_tail = NULL;
static StructInfo *struct_head = NULL;

void enter_scope(void)
{
    if (depth + 1 >= MAX_DEPTH) {
        fprintf(stderr, "too many nested scopes\n");
        exit(1);
    }
    depth++;
    scopes[depth] = NULL;
}

void exit_scope(void)
{
    /* symbols are not freed, they stay in the "all" list for printing */
    scopes[depth] = NULL;
    depth--;
}

int current_scope(void)
{
    return depth;
}

/* gives a local variable a unique name for the IR. If a function has two
   variables called x in different blocks, the second becomes x_1, and so on.
   A local with the same name as a global also gets a suffix. */
static char *make_ir_name(const char *name, const char *func)
{
    Symbol *s;
    int same = 0;
    char buf[128];

    if (func == NULL)
        return strdup(name);

    for (s = all_head; s; s = s->next_all) {
        if (strcmp(s->name, name) != 0)
            continue;
        if (s->func == NULL || strcmp(s->func, func) == 0)
            same++;
    }
    if (same == 0)
        return strdup(name);
    sprintf(buf, "%s_%d", name, same);
    return strdup(buf);
}

Symbol *insert_symbol(char *name, SymKind kind, Type type, int line, char *func)
{
    Symbol *s = calloc(1, sizeof(Symbol));
    s->name = name;
    s->kind = kind;
    s->type = type;
    s->line = line;
    s->scope = depth;
    s->func = func;
    s->ir_name = (kind == SYM_FUNC) ? strdup(name) : make_ir_name(name, func);

    s->next_in_scope = scopes[depth];
    scopes[depth] = s;

    if (all_tail)
        all_tail->next_all = s;
    else
        all_head = s;
    all_tail = s;
    return s;
}

Symbol *lookup_current(const char *name)
{
    Symbol *s;
    for (s = scopes[depth]; s; s = s->next_in_scope)
        if (strcmp(s->name, name) == 0)
            return s;
    return NULL;
}

Symbol *lookup(const char *name)
{
    int i;
    Symbol *s;
    for (i = depth; i >= 0; i--)
        for (s = scopes[i]; s; s = s->next_in_scope)
            if (strcmp(s->name, name) == 0)
                return s;
    return NULL;
}

StructInfo *add_struct(char *name)
{
    StructInfo *st = calloc(1, sizeof(StructInfo));
    st->name = name;
    st->next = struct_head;
    struct_head = st;
    return st;
}

StructInfo *find_struct(const char *name)
{
    StructInfo *st;
    for (st = struct_head; st; st = st->next)
        if (strcmp(st->name, name) == 0)
            return st;
    return NULL;
}

int member_index(StructInfo *s, const char *member)
{
    int i;
    for (i = 0; i < s->count; i++)
        if (strcmp(s->member_names[i], member) == 0)
            return i;
    return -1;
}

Symbol *all_symbols(void)
{
    return all_head;
}

static const char *kind_str(SymKind k)
{
    switch (k) {
    case SYM_VAR:   return "variable";
    case SYM_PARAM: return "parameter";
    case SYM_FUNC:  return "function";
    }
    return "?";
}

void print_symbol_table(void)
{
    Symbol *s;
    StructInfo *st;
    int i;
    char typebuf[160];

    printf("%-12s %-10s %-26s %-6s %-10s %-5s %s\n",
           "NAME", "KIND", "TYPE", "SCOPE", "FUNCTION", "LINE", "IR NAME");
    printf("------------ ---------- -------------------------- ------ ---------- ----- --------\n");
    for (s = all_head; s; s = s->next_all) {
        if (s->kind == SYM_FUNC) {
            /* show functions like "int (int, float)" */
            sprintf(typebuf, "%s (", type_str(s->type));
            for (i = 0; i < s->param_count; i++) {
                strcat(typebuf, type_str(s->param_types[i]));
                if (i < s->param_count - 1)
                    strcat(typebuf, ", ");
            }
            strcat(typebuf, ")");
        } else {
            strcpy(typebuf, type_str(s->type));
        }
        printf("%-12s %-10s %-26s %-6d %-10s %-5d %s\n",
               s->name, kind_str(s->kind), typebuf, s->scope,
               s->func ? s->func : "-", s->line, s->ir_name);
    }

    if (struct_head) {
        printf("\nStruct types:\n");
        for (st = struct_head; st; st = st->next) {
            printf("  struct %s {", st->name);
            for (i = 0; i < st->count; i++)
                printf(" %s %s (offset %d);", type_str(st->member_types[i]),
                       st->member_names[i], i * 8);
            printf(" }  size = %d bytes\n", st->count * 8);
        }
    }
}
