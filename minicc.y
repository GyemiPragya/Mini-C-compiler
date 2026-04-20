%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symbol_table.h"
#include "tac.h"
#include "parsetree.h"
#include "optimizer.h"
#include "codegen.h"

SymbolTable symtab;
TACList     taclist;
int         sem_errors = 0;

extern int  yyline;
extern int  yylex(void);
void        yyerror(const char *s);

static char *new_temp(void);
static char *new_label(void);

PTNode *parse_tree_root = NULL;

#define LABEL_STACK_SIZE 64
static char *label_stack[LABEL_STACK_SIZE];
static int   label_top = 0;
static void push_label(const char *l) { label_stack[label_top++] = strdup(l); }
static char *pop_label(void)          { return label_stack[--label_top]; }

#define PT_STACK_SIZE 256
static PTNode *pt_stack[PT_STACK_SIZE];
static int     pt_top = 0;
static void pt_push(PTNode *n) { pt_stack[pt_top++] = n; }
static PTNode *pt_pop(void)    { return pt_stack[--pt_top]; }
%}

%union {
    int     ival;
    float   fval;
    char   *sval;
    void   *pnode;
}

%token <ival> INT_NUM CHAR_LITERAL
%token <fval> FLOAT_NUM
%token <sval> ID STRING_LITERAL

%token INT FLOAT CHAR VOID
%token IF ELSE WHILE FOR RETURN
%token PRINTF SCANF
%token PLUS MINUS TIMES DIVIDE ASSIGN
%token EQ NEQ LT GT LEQ GEQ AND OR NOT
%token LPAREN RPAREN LBRACE RBRACE SEMICOLON COMMA

%type <sval>  expr decl_type func_ret_type
%type <pnode> stmt decl_stmt assign_stmt return_stmt
%type <pnode> if_stmt while_stmt for_stmt
%type <pnode> else_part block

%right ASSIGN
%left  OR
%left  AND
%left  EQ NEQ
%left  LT GT LEQ GEQ
%left  PLUS MINUS
%left  TIMES DIVIDE
%right NOT UMINUS

%%

program
    : func_list
      {
          PTNode *prog = pt_leaf("Program");
          for (int i = 0; i < pt_top; i++)
              if (prog->num_children < MAX_CHILDREN)
                  prog->children[prog->num_children++] = pt_stack[i];
          pt_top = 0;
          parse_tree_root = prog;
      }
    ;

func_list
    : func_list func_def
    | func_def
    ;

func_ret_type
    : decl_type  { $$ = $1; }
    | VOID       { $$ = "void"; }
    ;

func_def
    : func_ret_type ID LPAREN param_list_opt RPAREN
      { tac_emit_func(&taclist, $2); pt_push(pt_leaf("__MARKER__")); }
      LBRACE stmt_list RBRACE
      {
          char label[64];
          snprintf(label, sizeof(label), "FuncDef: %s %s(...)", $1, $2);
          PTNode *fn = pt_leaf(label);
          PTNode *tmp[PT_STACK_SIZE];
          int cnt = 0;
          while (pt_top > 0) {
              PTNode *child = pt_pop();
              if (strcmp(child->label, "__MARKER__") == 0) { free(child); break; }
              tmp[cnt++] = child;
          }
          for (int i = cnt - 1; i >= 0; i--)
              if (fn->num_children < MAX_CHILDREN)
                  fn->children[fn->num_children++] = tmp[i];
          pt_push(fn);
      }
    ;

param_list_opt : param_list | /* empty */ ;
param_list : param_list COMMA param | param ;
param
    : decl_type ID
      {
          if (sym_insert(&symtab, $2, $1, yyline) == -1) {
              fprintf(stderr, "Semantic Error (line %d): Duplicate parameter '%s'\n", yyline, $2);
              sem_errors++;
          }
      }
    ;

decl_type : INT { $$="int"; } | FLOAT { $$="float"; } | CHAR { $$="char"; } ;

stmt_list
    : stmt_list stmt  { if ($2) pt_push((PTNode*)$2); }
    | /* empty */
    ;

stmt
    : decl_stmt    { $$ = $1; }
    | assign_stmt  { $$ = $1; }
    | if_stmt      { $$ = $1; }
    | while_stmt   { $$ = $1; }
    | for_stmt     { $$ = $1; }
    | return_stmt  { $$ = $1; }
    | printf_stmt  { $$ = pt_leaf("printf(...)"); }
    | scanf_stmt   { $$ = pt_leaf("scanf(...)");  }
    | expr SEMICOLON { char b[64]; snprintf(b,sizeof(b),"Expr: %s",$1); $$ = pt_leaf(b); }
    | SEMICOLON    { $$ = NULL; }
    ;

decl_stmt
    : decl_type ID SEMICOLON
      {
          if (sym_insert(&symtab, $2, $1, yyline) == -1) {
              fprintf(stderr, "Semantic Error (line %d): Variable '%s' already declared\n", yyline, $2);
              sem_errors++;
          }
          char b[64]; snprintf(b, sizeof(b), "Decl: %s %s", $1, $2);
          $$ = pt_leaf(b);
      }
    | decl_type ID ASSIGN expr SEMICOLON
      {
          if (sym_insert(&symtab, $2, $1, yyline) == -1) {
              fprintf(stderr, "Semantic Error (line %d): Variable '%s' already declared\n", yyline, $2);
              sem_errors++;
          } else {
              tac_emit_assign(&taclist, $2, $4);
              Symbol *s = sym_lookup(&symtab, $2);
              if (s) s->is_initialized = 1;
          }
          char b[64]; snprintf(b, sizeof(b), "Decl: %s %s = %s", $1, $2, $4);
          $$ = pt_leaf(b);
      }
    ;

assign_stmt
    : ID ASSIGN expr SEMICOLON
      {
          Symbol *s = sym_lookup(&symtab, $1);
          if (!s) {
              fprintf(stderr, "Semantic Error (line %d): Undeclared variable '%s'\n", yyline, $1);
              sem_errors++;
          } else {
              tac_emit_assign(&taclist, $1, $3);
              s->is_initialized = 1;
          }
          char b[64]; snprintf(b, sizeof(b), "Assign: %s = %s", $1, $3);
          $$ = pt_leaf(b);
      }
    ;

if_stmt
    : IF LPAREN expr RPAREN
      {
          char *lfalse = new_label();
          tac_emit_ifnot_goto(&taclist, $3, lfalse);
          push_label($3);
          push_label(lfalse);
      }
      block else_part
      {
          char *cond   = pop_label();
          PTNode *blk  = (PTNode*)$6;
          PTNode *els  = (PTNode*)$7;
          char b[64];
          snprintf(b, sizeof(b), "If: (%s)", cond);
          PTNode *ifnode = pt_node(b, blk, els, NULL);
          $$ = ifnode;
      }
    ;

else_part
    : ELSE
      {
          char *lend   = new_label();
          tac_emit_goto(&taclist, lend);
          char *lfalse = pop_label();
          tac_emit_label(&taclist, lfalse);
          free(lfalse);
          push_label(lend);
      }
      block
      {
          char *lend = pop_label();
          tac_emit_label(&taclist, lend);
          free(lend);
          $$ = pt_node("Else", (PTNode*)$3, NULL);
      }
    | /* no else */
      {
          char *lfalse = pop_label();
          tac_emit_label(&taclist, lfalse);
          free(lfalse);
          $$ = NULL;
      }
    ;

while_stmt
    : WHILE
      {
          char *lcond = new_label();
          tac_emit_label(&taclist, lcond);
          push_label(lcond);
      }
      LPAREN expr RPAREN
      {
          char *lend = new_label();
          tac_emit_ifnot_goto(&taclist, $4, lend);
          push_label(lend);
          push_label($4);
      }
      block
      {
          char *cond  = pop_label();
          char *lend  = pop_label();
          char *lcond = pop_label();
          tac_emit_goto(&taclist, lcond);
          tac_emit_label(&taclist, lend);
          free(lend); free(lcond);
          char b[64]; snprintf(b, sizeof(b), "While: (%s)", cond);
          $$ = pt_node(b, (PTNode*)$7, NULL);
      }
    ;

for_stmt
    : FOR LPAREN for_init SEMICOLON
      {
          char *lcond = new_label();
          tac_emit_label(&taclist, lcond);
          push_label(lcond);
      }
      expr SEMICOLON
      {
          char *lbody = new_label();
          char *lend  = new_label();
          tac_emit_if_goto(&taclist, $6, lbody);
          tac_emit_goto   (&taclist, lend);
          tac_emit_label  (&taclist, lbody);
          push_label(lend);
          push_label($6);
      }
      for_update RPAREN
      {
          char *cond  = pop_label();
          char *lend  = pop_label();
          char *lcond = pop_label();
          tac_emit_goto(&taclist, lcond);
          push_label(lend);
          push_label(cond);
          free(lcond);
      }
      block
      {
          char *cond = pop_label();
          char *lend = pop_label();
          tac_emit_label(&taclist, lend);
          free(lend);
          char b[64]; snprintf(b, sizeof(b), "For: (%s)", cond);
          $$ = pt_node(b, (PTNode*)$12, NULL);
      }
    ;

for_init
    : decl_type ID ASSIGN expr
      {
          if (sym_insert(&symtab, $2, $1, yyline) == -1) {
              fprintf(stderr, "Semantic Error (line %d): Variable '%s' already declared\n", yyline, $2);
              sem_errors++;
          } else {
              tac_emit_assign(&taclist, $2, $4);
              Symbol *s = sym_lookup(&symtab, $2);
              if (s) s->is_initialized = 1;
          }
      }
    | ID ASSIGN expr
      {
          Symbol *s = sym_lookup(&symtab, $1);
          if (!s) {
              fprintf(stderr, "Semantic Error (line %d): Undeclared variable '%s'\n", yyline, $1);
              sem_errors++;
          } else {
              tac_emit_assign(&taclist, $1, $3); s->is_initialized = 1;
          }
      }
    | /* empty */
    ;

for_update
    : ID ASSIGN expr
      {
          Symbol *s = sym_lookup(&symtab, $1);
          if (!s) {
              fprintf(stderr, "Semantic Error (line %d): Undeclared variable '%s'\n", yyline, $1);
              sem_errors++;
          } else {
              tac_emit_assign(&taclist, $1, $3);
          }
      }
    | /* empty */
    ;

block
    : LBRACE
      { push_label("__BLOCK__"); pt_push(pt_leaf("__MARKER__")); }
      stmt_list RBRACE
      {
          PTNode *blk = pt_leaf("Block");
          char *marker = pop_label();
          (void)marker;
          PTNode *collected[PT_STACK_SIZE];
          int n = 0;
          while (pt_top > 0) {
              PTNode *child = pt_pop();
              if (strcmp(child->label, "__MARKER__") == 0) { free(child); break; }
              collected[n++] = child;
          }
          for (int i = n-1; i >= 0; i--)
              if (blk->num_children < MAX_CHILDREN)
                  blk->children[blk->num_children++] = collected[i];
          $$ = blk;
      }
    ;

return_stmt
    : RETURN expr SEMICOLON
      {
          tac_emit_return(&taclist, $2);
          char b[64]; snprintf(b, sizeof(b), "Return: %s", $2);
          $$ = pt_leaf(b);
      }
    | RETURN SEMICOLON
      {
          tac_emit_return(&taclist, "");
          $$ = pt_leaf("Return");
      }
    ;

printf_stmt : PRINTF LPAREN arg_list RPAREN SEMICOLON ;
scanf_stmt  : SCANF  LPAREN arg_list RPAREN SEMICOLON ;
arg_list    : arg_list COMMA expr | expr ;

expr
    : expr PLUS   expr  { char *t=new_temp(); tac_emit_binary(&taclist,t,$1,"+",$3); $$=t; }
    | expr MINUS  expr  { char *t=new_temp(); tac_emit_binary(&taclist,t,$1,"-",$3); $$=t; }
    | expr TIMES  expr  { char *t=new_temp(); tac_emit_binary(&taclist,t,$1,"*",$3); $$=t; }
    | expr DIVIDE expr  { char *t=new_temp(); tac_emit_binary(&taclist,t,$1,"/",$3); $$=t; }
    | expr EQ     expr  { char *t=new_temp(); tac_emit_binary(&taclist,t,$1,"==",$3); $$=t; }
    | expr NEQ    expr  { char *t=new_temp(); tac_emit_binary(&taclist,t,$1,"!=",$3); $$=t; }
    | expr LT     expr  { char *t=new_temp(); tac_emit_binary(&taclist,t,$1,"<",$3); $$=t; }
    | expr GT     expr  { char *t=new_temp(); tac_emit_binary(&taclist,t,$1,">",$3); $$=t; }
    | expr LEQ    expr  { char *t=new_temp(); tac_emit_binary(&taclist,t,$1,"<=",$3); $$=t; }
    | expr GEQ    expr  { char *t=new_temp(); tac_emit_binary(&taclist,t,$1,">=",$3); $$=t; }
    | expr AND    expr  { char *t=new_temp(); tac_emit_binary(&taclist,t,$1,"&&",$3); $$=t; }
    | expr OR     expr  { char *t=new_temp(); tac_emit_binary(&taclist,t,$1,"||",$3); $$=t; }
    | NOT expr          { char *t=new_temp(); tac_emit_binary(&taclist,t,"!",$2,""); $$=t; }
    | MINUS expr %prec UMINUS
                        { char *t=new_temp(); tac_emit_binary(&taclist,t,"-",$2,""); $$=t; }
    | LPAREN expr RPAREN { $$ = $2; }
    | ID
      {
          if (!sym_lookup(&symtab, $1)) {
              fprintf(stderr, "Semantic Error (line %d): Undeclared variable '%s'\n", yyline, $1);
              sem_errors++;
          }
          $$ = $1;
      }
    | INT_NUM      { char *b=malloc(20); sprintf(b,"%d",$1);         $$=b; }
    | FLOAT_NUM    { char *b=malloc(20); sprintf(b,"%.6f",$1);       $$=b; }
    | CHAR_LITERAL { char *b=malloc(8);  sprintf(b,"'%c'",(char)$1); $$=b; }
    | STRING_LITERAL { $$=$1; }
    ;

%%

static char *new_temp(void)  { char *b=malloc(16); tac_new_temp (&taclist,b); return b; }
static char *new_label(void) { char *b=malloc(16); tac_new_label(&taclist,b); return b; }

void yyerror(const char *s) {
    fprintf(stderr, "Syntax Error (line %d): %s\n", yyline, s);
}

int main(int argc, char *argv[]) {
    sym_init(&symtab);
    tac_init(&taclist);

    if (argc > 1) {
        extern FILE *yyin;
        yyin = fopen(argv[1], "r");
        if (!yyin) { perror("Cannot open file"); return 1; }
    }

    printf("=== Mini C Compiler — Complete (All Phases) ===\n");
    printf("Lexical + Syntax Analysis...\n");

    if (yyparse() != 0) { fprintf(stderr, "Parsing failed.\n"); return 1; }

    printf("Parsing successful!\n");
    if (sem_errors > 0)
        fprintf(stderr, "\n%d semantic error(s) found.\n", sem_errors);
    else
        printf("Semantic analysis passed — no errors.\n");

    /* 1. Parse Tree */
    pt_print(parse_tree_root);

    /* 2. Symbol Table */
    sym_print(&symtab);

    /* 3. Original TAC */
    printf("\n--- BEFORE OPTIMIZATION ---");
    tac_print(&taclist);

    /* 4. Optimize — make a copy first for comparison */
    TACList original = taclist;
    optimize(&taclist);

    /* 5. Optimization report */
    optimizer_print_comparison(&original, &taclist);

    /* 6. Optimized TAC */
    printf("--- AFTER OPTIMIZATION ---");
    tac_print(&taclist);

    /* 7. Target Code */
    codegen(&taclist);

    pt_free(parse_tree_root);
    return (sem_errors > 0) ? 2 : 0;
}
