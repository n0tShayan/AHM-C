
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "symtab.h"
#include "semantic.h"
#include "ir.h"
#include "optimizer.h"
#include "codegen.h"

/* from the flex / bison generated files */
extern FILE *yyin;
extern int yylineno;
extern int lex_errors;
extern int syntax_errors;
extern Node *ast_root;
int yyparse(void);
void yyrestart(FILE *f);
void print_tokens(FILE *f);

static void banner(const char *title)
{
    printf("\n==================== %s ====================\n", title);
}

static void usage(void)
{
    printf("AHM-C compiler (subset of C to x86-64)\n\n");
    printf("usage: ahmc <file.c> [options]\n\n");
    printf("  --tokens      show the tokens (lexical analysis)\n");
    printf("  --ast         show the syntax tree (syntax analysis)\n");
    printf("  --symbols     show the symbol table (semantic analysis)\n");
    printf("  --ir          show the three address code\n");
    printf("  --opt         show the optimized code\n");
    printf("  --asm         show the generated assembly\n");
    printf("  --all         show all of the above\n");
    printf("  --no-opt      do not run the optimizer\n");
    printf("  --target=windows | --target=linux\n");
    printf("  -o <file>     name of the assembly file (default: <file>.s)\n");
    printf("  --run         build the program with gcc and run it\n");
}

/* "tests/prog.c" -> "tests/prog" + ext */
static char *change_ext(const char *path, const char *ext)
{
    char *res = malloc(strlen(path) + strlen(ext) + 1);
    char *dot, *slash;
    strcpy(res, path);
    dot = strrchr(res, '.');
    slash = strrchr(res, '/');
    if (!slash)
        slash = strrchr(res, '\\');
    if (dot && (!slash || dot > slash))
        *dot = '\0';
    strcat(res, ext);
    return res;
}

static void stop(int errors)
{
    printf("\nCompilation failed with %d error(s).\n", errors);
    exit(1);
}

int main(int argc, char *argv[])
{
    const char *src = NULL;
    char *asm_file = NULL;
    int show_tokens = 0, show_ast = 0, show_symbols = 0;
    int show_ir = 0, show_opt = 0, show_asm = 0;
    int do_opt = 1, run = 0, i;
    int target;
    FILE *f, *asm_out;

#ifdef _WIN32
    target = TARGET_WINDOWS;
#else
    target = TARGET_LINUX;
#endif

    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--tokens") == 0)       show_tokens = 1;
        else if (strcmp(argv[i], "--ast") == 0)     show_ast = 1;
        else if (strcmp(argv[i], "--symbols") == 0) show_symbols = 1;
        else if (strcmp(argv[i], "--ir") == 0)      show_ir = 1;
        else if (strcmp(argv[i], "--opt") == 0)     show_opt = 1;
        else if (strcmp(argv[i], "--asm") == 0)     show_asm = 1;
        else if (strcmp(argv[i], "--all") == 0)
            show_tokens = show_ast = show_symbols = show_ir = show_opt = show_asm = 1;
        else if (strcmp(argv[i], "--no-opt") == 0)  do_opt = 0;
        else if (strcmp(argv[i], "--run") == 0)     run = 1;
        else if (strcmp(argv[i], "--target=linux") == 0)   target = TARGET_LINUX;
        else if (strcmp(argv[i], "--target=windows") == 0) target = TARGET_WINDOWS;
        else if (strcmp(argv[i], "-o") == 0 && i + 1 < argc) asm_file = argv[++i];
        else if (argv[i][0] == '-') {
            printf("unknown option %s\n\n", argv[i]);
            usage();
            return 1;
        } else {
            src = argv[i];
        }
    }

    if (!src) {
        usage();
        return 1;
    }
    f = fopen(src, "r");
    if (!f) {
        printf("cannot open %s\n", src);
        return 1;
    }
    if (!asm_file)
        asm_file = change_ext(src, ".s");

    printf("AHM-C compiler: %s\n", src);

    /* ---- phase 1: lexical analysis ---- */
    if (show_tokens) {
        banner("PHASE 1: LEXICAL ANALYSIS");
        print_tokens(f);
        /* start again from the top of the file for the parser */
        rewind(f);
        yyrestart(f);
        yylineno = 1;
        lex_errors = 0;
    }

    /* ---- phase 2: syntax analysis (the parser calls the lexer) ---- */
    yyin = f;
    yyparse();
    fclose(f);
    if (lex_errors + syntax_errors > 0)
        stop(lex_errors + syntax_errors);

    if (show_ast) {
        banner("PHASE 2: SYNTAX ANALYSIS (syntax tree)");
        print_ast(ast_root, 0);
    }

    /* ---- phase 3: semantic analysis ---- */
    if (show_symbols)
        banner("PHASE 3: SEMANTIC ANALYSIS");
    analyze_program(ast_root);
    if (semantic_errors > 0)
        stop(semantic_errors);
    if (show_symbols) {
        printf("No semantic errors, %d warning(s).\n\n", semantic_warnings);
        print_symbol_table();
    }

    /* ---- phase 4: intermediate code ---- */
    generate_ir(ast_root);
    if (show_ir) {
        banner("PHASE 4: INTERMEDIATE CODE (three address code)");
        print_ir();
    }

    /* ---- phase 5: optimization ---- */
    if (do_opt) {
        optimize_ir();
        if (show_opt) {
            banner("PHASE 5: OPTIMIZED CODE");
            print_ir();
            printf("\n");
            print_opt_stats();
        }
    }

    /* ---- phase 6: code generation ---- */
    asm_out = fopen(asm_file, "w");
    if (!asm_out) {
        printf("cannot write %s\n", asm_file);
        return 1;
    }
    generate_asm(asm_out, target);
    fclose(asm_out);

    if (show_asm) {
        char line[512];
        banner("PHASE 6: TARGET CODE (x86-64 assembly)");
        asm_out = fopen(asm_file, "r");
        while (fgets(line, sizeof(line), asm_out))
            fputs(line, stdout);
        fclose(asm_out);
    }

    printf("\nCompiled successfully. Assembly written to %s\n", asm_file);

    if (run) {
        char cmd[1024];
        char *exe = change_ext(src, target == TARGET_WINDOWS ? ".exe" : "");
        if (strcmp(exe, src) == 0)
            exe = change_ext(src, ".out");
        sprintf(cmd, "gcc \"%s\" -o \"%s\"", asm_file, exe);
        printf("Building: %s\n", cmd);
        fflush(stdout);
        if (system(cmd) != 0) {
            printf("gcc could not build the program\n");
            return 1;
        }
        banner("PROGRAM OUTPUT");
        fflush(stdout);
#ifdef _WIN32
        for (i = 0; exe[i]; i++)
            if (exe[i] == '/')
                exe[i] = '\\';      /* cmd.exe wants backslashes */
        sprintf(cmd, "\"%s\"", exe);
#else
        if (strchr(exe, '/'))
            sprintf(cmd, "\"%s\"", exe);
        else
            sprintf(cmd, "./\"%s\"", exe);
#endif
        system(cmd);
    }
    return 0;
}
