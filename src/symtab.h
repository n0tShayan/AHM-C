
#ifndef SYMTAB_H
#define SYMTAB_H

#include "ast.h"

#define MAX_PARAMS  16
#define MAX_MEMBERS 32

typedef enum {
    SYM_VAR,
    SYM_PARAM,
    SYM_FUNC
} SymKind;

typedef struct Symbol {
    char *name;
    SymKind kind;
    Type type;              /* variable type, or return type for functions */
    int scope;              /* 0 = global */
    int line;
    char *func;             /* function it belongs to, NULL for globals */
    char *ir_name;          /* unique name used in the IR (handles shadowing) */

    /* only for functions */
    int param_count;
    Type param_types[MAX_PARAMS];

    struct Symbol *next_in_scope;   /* chain inside one scope */
    struct Symbol *next_all;        /* chain of every symbol, for printing */
} Symbol;

/* struct definitions are kept in their own table, like struct tags in C */
typedef struct StructInfo {
    char *name;
    int count;
    char *member_names[MAX_MEMBERS];
    Type member_types[MAX_MEMBERS];
    struct StructInfo *next;
} StructInfo;

void      enter_scope(void);
void      exit_scope(void);
int       current_scope(void);

Symbol   *insert_symbol(char *name, SymKind kind, Type type, int line, char *func);
Symbol   *lookup(const char *name);              /* all scopes */
Symbol   *lookup_current(const char *name);      /* innermost scope only */

StructInfo *add_struct(char *name);
StructInfo *find_struct(const char *name);
int         member_index(StructInfo *s, const char *member);

Symbol   *all_symbols(void);
void      print_symbol_table(void);

#endif
