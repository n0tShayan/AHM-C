
%option noyywrap
%option yylineno
%option nounput
%option noinput

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "parser.tab.h"

int lex_errors = 0;

/* remember the line of every token, the parser uses it as @n.first_line */
#define YY_USER_ACTION yylloc.first_line = yylineno;

static char *copy_str(const char *s, int len)
{
    char *p = malloc(len + 1);
    memcpy(p, s, len);
    p[len] = '\0';
    return p;
}
%}

DIGIT       [0-9]
LETTER      [A-Za-z_]
ID          {LETTER}({LETTER}|{DIGIT})*

%%

^[ \t]*"#".*            { /* #include and other preprocessor lines are skipped */ }
"//".*                  { /* single line comment */ }
"/*"([^*]|"*"+[^*/])*"*"+"/"   { /* block comment, yylineno is updated by flex */ }
"/*"                    { printf("Lexical error (line %d): comment is not closed\n", yylineno);
                          lex_errors++;
                          return 0; }

"int"                   { return INT; }
"float"                 { return FLOAT; }
"void"                  { return VOID; }
"struct"                { return STRUCT; }
"if"                    { return IF; }
"else"                  { return ELSE; }
"while"                 { return WHILE; }
"for"                   { return FOR; }
"return"                { return RETURN; }
"break"                 { return BREAK; }
"continue"              { return CONTINUE; }
"printf"                { return PRINTF; }

{DIGIT}+"."{DIGIT}*     { yylval.fval = atof(yytext); return FLOAT_LIT; }
"."{DIGIT}+             { yylval.fval = atof(yytext); return FLOAT_LIT; }
{DIGIT}+{LETTER}({LETTER}|{DIGIT})*  {
                          printf("Lexical error (line %d): invalid identifier '%s'\n", yylineno, yytext);
                          lex_errors++;
                          yylval.sval = strdup(yytext);
                          return ID; }
{DIGIT}+                { yylval.ival = atoi(yytext); return INT_LIT; }
{ID}                    { yylval.sval = strdup(yytext); return ID; }

\"([^\"\\\n]|\\.)*\"    { /* keep the text without the quotes, escapes stay as they are */
                          yylval.sval = copy_str(yytext + 1, yyleng - 2);
                          return STRING_LIT; }
\"([^\"\\\n]|\\.)*      { printf("Lexical error (line %d): string is not closed\n", yylineno);
                          lex_errors++;
                          yylval.sval = strdup("");
                          return STRING_LIT; }

"=="                    { return EQ; }
"!="                    { return NE; }
"<="                    { return LE; }
">="                    { return GE; }
"&&"                    { return AND; }
"||"                    { return OR; }
"++"                    { return INC; }
"--"                    { return DEC; }
"+="                    { return ADD_ASSIGN; }
"-="                    { return SUB_ASSIGN; }

[-+*/%<>=!(){}\[\];,.]  { return yytext[0]; }

[ \t\r\n]+              { /* whitespace */ }

.                       { printf("Lexical error (line %d): unexpected character '%s'\n", yylineno, yytext);
                          lex_errors++; }

%%

/* name of a token, used when printing the token table */
const char *token_name(int tok)
{
    static char single[16];
    switch (tok) {
    case INT:        return "KEYWORD";
    case FLOAT:      return "KEYWORD";
    case VOID:       return "KEYWORD";
    case STRUCT:     return "KEYWORD";
    case IF:         return "KEYWORD";
    case ELSE:       return "KEYWORD";
    case WHILE:      return "KEYWORD";
    case FOR:        return "KEYWORD";
    case RETURN:     return "KEYWORD";
    case BREAK:      return "KEYWORD";
    case CONTINUE:   return "KEYWORD";
    case PRINTF:     return "KEYWORD";
    case ID:         return "IDENTIFIER";
    case INT_LIT:    return "INT_CONST";
    case FLOAT_LIT:  return "FLOAT_CONST";
    case STRING_LIT: return "STRING";
    case EQ: case NE: case LE: case GE:
                     return "REL_OP";
    case AND: case OR:
                     return "LOGIC_OP";
    case INC: case DEC:
                     return "INC_DEC_OP";
    case ADD_ASSIGN: case SUB_ASSIGN:
                     return "ASSIGN_OP";
    }
    switch (tok) {
    case '+': case '-': case '*': case '/': case '%':
        return "ARITH_OP";
    case '<': case '>':
        return "REL_OP";
    case '=':
        return "ASSIGN_OP";
    case '!':
        return "LOGIC_OP";
    case '(': case ')': case '{': case '}': case '[': case ']':
    case ';': case ',': case '.':
        return "PUNCTUATION";
    }
    sprintf(single, "TOKEN_%d", tok);
    return single;
}

/* Runs only the lexer over the file and prints every token in a table.
   Used by the --tokens option. */
void print_tokens(FILE *f)
{
    int tok, count = 0;

    yyin = f;
    yylineno = 1;
    printf("%-6s %-14s %s\n", "LINE", "TOKEN", "LEXEME");
    printf("------ -------------- ----------------\n");
    while ((tok = yylex()) != 0) {
        count++;
        if (tok == STRING_LIT)
            printf("%-6d %-14s \"%s\"\n", yylineno, token_name(tok), yylval.sval);
        else
            printf("%-6d %-14s %s\n", yylineno, token_name(tok), yytext);
    }
    printf("\nTotal tokens: %d, lexical errors: %d\n", count, lex_errors);
}
