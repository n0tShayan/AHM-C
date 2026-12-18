%code requires {
#include "ast.h"
}

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

int yylex(void);
extern int yylineno;
void yyerror(const char *msg);

Node *ast_root = NULL;
int syntax_errors = 0;

static Node *make_binop(int op, Node *l, Node *r)
{
    Node *n = new_node(N_BINOP, yylineno);
    n->op = op;
    n->left = l;
    n->right = r;
    return n;
}

/* x += e, x -= e, x++ and x-- are all turned into  x = x op e  here,
   so the later phases only need to handle a normal assignment */
static Node *make_compound(Node *target, int op, Node *value)
{
    Node *n = new_node(N_ASSIGN, yylineno);
    n->left = target;
    n->right = make_binop(op, target, value);
    return n;
}

static Node *make_int(int v)
{
    Node *n = new_node(N_INT_LIT, yylineno);
    n->ival = v;
    return n;
}
%}

%union {
    int ival;
    double fval;
    char *sval;
    Node *node;
    Type type;
}

%define parse.error verbose
%locations

%token INT "int" FLOAT "float" VOID "void" STRUCT "struct"
%token IF "if" ELSE "else" WHILE "while" FOR "for" RETURN "return"
%token BREAK "break" CONTINUE "continue" PRINTF "printf"
%token EQ "==" NE "!=" LE "<=" GE ">=" AND "&&" OR "||"
%token INC "++" DEC "--" ADD_ASSIGN "+=" SUB_ASSIGN "-="
%token <sval> ID "identifier"
%token <ival> INT_LIT "integer constant"
%token <fval> FLOAT_LIT "float constant"
%token <sval> STRING_LIT "string"

%type <node> program ext_list ext_def struct_def member_list member
%type <node> var_decl var_list var_item func_def param_opt param_list param
%type <node> block item_list item stmt opt_expr expr lvalue
%type <node> arg_opt arg_list printf_args
%type <type> type_spec

/* lowest precedence first */
%right '=' ADD_ASSIGN SUB_ASSIGN
%left OR
%left AND
%left EQ NE
%left '<' '>' LE GE
%left '+' '-'
%left '*' '/' '%'
%right '!' UMINUS CAST
%nonassoc LOWER_THAN_ELSE
%nonassoc ELSE

%%

program
    : ext_list                      { ast_root = new_node(N_PROGRAM, 1);
                                      ast_root->list = $1;
                                      $$ = ast_root; }
    ;

ext_list
    : /* empty */                   { $$ = NULL; }
    | ext_list ext_def              { $$ = append_node($1, $2); }
    ;

ext_def
    : struct_def                    { $$ = $1; }
    | var_decl                      { $$ = $1; }
    | func_def                      { $$ = $1; }
    ;

/* ---------- structs ---------- */

struct_def
    : STRUCT ID '{' member_list '}' ';'
                                    { $$ = new_node(N_STRUCT_DEF, @2.first_line);
                                      $$->name = $2;
                                      $$->list = $4; }
    ;

member_list
    : member                        { $$ = $1; }
    | member_list member            { $$ = append_node($1, $2); }
    ;

member
    : type_spec ID ';'              { $$ = new_node(N_VAR_DECL, yylineno);
                                      $$->name = $2;
                                      $$->vtype = $1; }
    ;

type_spec
    : INT                           { $$ = make_type(TY_INT, NULL, 0); }
    | FLOAT                         { $$ = make_type(TY_FLOAT, NULL, 0); }
    | VOID                          { $$ = make_type(TY_VOID, NULL, 0); }
    | STRUCT ID                     { $$ = make_type(TY_STRUCT, $2, 0); }
    ;

/* ---------- variable declarations ---------- */

/* "int a, b[10], c = 5;" gives a list of three N_VAR_DECL nodes.
   var_item only knows the array size, so we fill in the base type here. */
var_decl
    : type_spec var_list ';'        { Node *p;
                                      for (p = $2; p; p = p->next) {
                                          int size = p->vtype.size;
                                          p->vtype = $1;
                                          p->vtype.size = size;
                                      }
                                      $$ = $2; }
    ;

var_list
    : var_item                      { $$ = $1; }
    | var_list ',' var_item         { $$ = append_node($1, $3); }
    ;

var_item
    : ID                            { $$ = new_node(N_VAR_DECL, yylineno);
                                      $$->name = $1; }
    | ID '[' INT_LIT ']'            { $$ = new_node(N_VAR_DECL, yylineno);
                                      $$->name = $1;
                                      $$->vtype.size = $3;
                                      if ($3 <= 0) {
                                          printf("Syntax error (line %d): array size must be greater than 0\n", yylineno);
                                          syntax_errors++;
                                      } }
    | ID '=' expr                   { $$ = new_node(N_VAR_DECL, yylineno);
                                      $$->name = $1;
                                      $$->left = $3; }
    ;

/* ---------- functions ---------- */

func_def
    : type_spec ID '(' param_opt ')' block
                                    { $$ = new_node(N_FUNC_DEF, @2.first_line);
                                      $$->vtype = $1;
                                      $$->name = $2;
                                      $$->list = $4;
                                      $$->body = $6; }
    ;

param_opt
    : /* empty */                   { $$ = NULL; }
    | VOID                          { $$ = NULL; }
    | param_list                    { $$ = $1; }
    ;

param_list
    : param                         { $$ = $1; }
    | param_list ',' param          { $$ = append_node($1, $3); }
    ;

param
    : type_spec ID                  { $$ = new_node(N_PARAM, yylineno);
                                      $$->vtype = $1;
                                      $$->name = $2; }
    ;

/* ---------- statements ---------- */

block
    : '{' item_list '}'             { $$ = new_node(N_BLOCK, yylineno);
                                      $$->list = $2; }
    ;

item_list
    : /* empty */                   { $$ = NULL; }
    | item_list item                { $$ = append_node($1, $2); }
    ;

item
    : var_decl                      { $$ = $1; }
    | stmt                          { $$ = $1; }
    ;

stmt
    : block                         { $$ = $1; }
    | expr ';'                      { $$ = new_node(N_EXPR_STMT, yylineno);
                                      $$->left = $1; }
    | ';'                           { $$ = new_node(N_EMPTY, yylineno); }
    | IF '(' expr ')' stmt %prec LOWER_THAN_ELSE
                                    { $$ = new_node(N_IF, yylineno);
                                      $$->cond = $3;
                                      $$->body = $5; }
    | IF '(' expr ')' stmt ELSE stmt
                                    { $$ = new_node(N_IF, yylineno);
                                      $$->cond = $3;
                                      $$->body = $5;
                                      $$->else_body = $7; }
    | WHILE '(' expr ')' stmt       { $$ = new_node(N_WHILE, yylineno);
                                      $$->cond = $3;
                                      $$->body = $5; }
    | FOR '(' opt_expr ';' opt_expr ';' opt_expr ')' stmt
                                    { $$ = new_node(N_FOR, yylineno);
                                      $$->init = $3;
                                      $$->cond = $5;
                                      $$->update = $7;
                                      $$->body = $9; }
    | FOR '(' var_decl opt_expr ';' opt_expr ')' stmt
                                    { $$ = new_node(N_FOR, yylineno);
                                      $$->init = $3;
                                      $$->cond = $4;
                                      $$->update = $6;
                                      $$->body = $8; }
    | RETURN expr ';'               { $$ = new_node(N_RETURN, yylineno);
                                      $$->left = $2; }
    | RETURN ';'                    { $$ = new_node(N_RETURN, yylineno); }
    | BREAK ';'                     { $$ = new_node(N_BREAK, yylineno); }
    | CONTINUE ';'                  { $$ = new_node(N_CONTINUE, yylineno); }
    | PRINTF '(' STRING_LIT printf_args ')' ';'
                                    { $$ = new_node(N_PRINTF, yylineno);
                                      $$->str = $3;
                                      $$->list = $4; }
    | error ';'                     { /* skip to the next ';' and keep parsing */
                                      yyerrok;
                                      $$ = new_node(N_EMPTY, yylineno); }
    ;

printf_args
    : /* empty */                   { $$ = NULL; }
    | printf_args ',' expr          { $$ = append_node($1, $3); }
    ;

opt_expr
    : /* empty */                   { $$ = NULL; }
    | expr                          { $$ = $1; }
    ;

/* ---------- expressions ---------- */

expr
    : expr '+' expr                 { $$ = make_binop(OP_ADD, $1, $3); }
    | expr '-' expr                 { $$ = make_binop(OP_SUB, $1, $3); }
    | expr '*' expr                 { $$ = make_binop(OP_MUL, $1, $3); }
    | expr '/' expr                 { $$ = make_binop(OP_DIV, $1, $3); }
    | expr '%' expr                 { $$ = make_binop(OP_MOD, $1, $3); }
    | expr '<' expr                 { $$ = make_binop(OP_LT, $1, $3); }
    | expr '>' expr                 { $$ = make_binop(OP_GT, $1, $3); }
    | expr LE expr                  { $$ = make_binop(OP_LE, $1, $3); }
    | expr GE expr                  { $$ = make_binop(OP_GE, $1, $3); }
    | expr EQ expr                  { $$ = make_binop(OP_EQ, $1, $3); }
    | expr NE expr                  { $$ = make_binop(OP_NE, $1, $3); }
    | expr AND expr                 { $$ = new_node(N_AND, yylineno);
                                      $$->left = $1;
                                      $$->right = $3; }
    | expr OR expr                  { $$ = new_node(N_OR, yylineno);
                                      $$->left = $1;
                                      $$->right = $3; }
    | '!' expr                      { $$ = new_node(N_NOT, yylineno);
                                      $$->left = $2; }
    | '-' expr %prec UMINUS         { $$ = new_node(N_NEG, yylineno);
                                      $$->left = $2; }
    | '(' type_spec ')' expr %prec CAST
                                    { $$ = new_node(N_CAST, yylineno);
                                      $$->vtype = $2;
                                      $$->left = $4; }
    | '(' expr ')'                  { $$ = $2; }
    | INT_LIT                       { $$ = make_int($1); }
    | FLOAT_LIT                     { $$ = new_node(N_FLOAT_LIT, yylineno);
                                      $$->fval = $1; }
    | lvalue                        { $$ = $1; }
    | ID '(' arg_opt ')'            { $$ = new_node(N_CALL, yylineno);
                                      $$->name = $1;
                                      $$->list = $3; }
    | lvalue '=' expr               { $$ = new_node(N_ASSIGN, yylineno);
                                      $$->left = $1;
                                      $$->right = $3; }
    | lvalue ADD_ASSIGN expr        { $$ = make_compound($1, OP_ADD, $3); }
    | lvalue SUB_ASSIGN expr        { $$ = make_compound($1, OP_SUB, $3); }
    | lvalue INC                    { $$ = make_compound($1, OP_ADD, make_int(1)); }
    | lvalue DEC                    { $$ = make_compound($1, OP_SUB, make_int(1)); }
    | INC lvalue                    { $$ = make_compound($2, OP_ADD, make_int(1)); }
    | DEC lvalue                    { $$ = make_compound($2, OP_SUB, make_int(1)); }
    ;

lvalue
    : ID                            { $$ = new_node(N_ID, yylineno);
                                      $$->name = $1; }
    | ID '[' expr ']'               { $$ = new_node(N_INDEX, yylineno);
                                      $$->name = $1;
                                      $$->left = $3; }
    | ID '.' ID                     { $$ = new_node(N_MEMBER, yylineno);
                                      $$->name = $1;
                                      $$->str = $3; }
    ;

arg_opt
    : /* empty */                   { $$ = NULL; }
    | arg_list                      { $$ = $1; }
    ;

arg_list
    : expr                          { $$ = $1; }
    | arg_list ',' expr             { $$ = append_node($1, $3); }
    ;

%%

void yyerror(const char *msg)
{
    printf("Syntax error (line %d): %s\n", yylineno, msg);
    syntax_errors++;
}
