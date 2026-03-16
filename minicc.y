%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symbol_table.h"
#include "tac.h"

SymbolTable symtab;
TACList     taclist;
int         sem_errors = 0;

extern int  yyline;
extern int  yylex(void);
void        yyerror(const char *s);

static char *new_temp(void);
static char *new_label(void);

#define LABEL_STACK_SIZE 64
static char *label_stack[LABEL_STACK_SIZE];
static int   label_top = 0;

static void push_label(const char *l) { label_stack[label_top++] = strdup(l); }
static char *pop_label(void)          { return label_stack[--label_top]; }
%}

%union {
    int    ival;
    float  fval;
    char  *sval;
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

%type <sval> expr decl_type func_ret_type

%right ASSIGN
%left  OR
%left  AND
%left  EQ NEQ
%left  LT GT LEQ GEQ
%left  PLUS MINUS
%left  TIMES DIVIDE
%right NOT UMINUS

%%

program   : func_list ;

func_list : func_list func_def | func_def ;

func_ret_type : decl_type { $$ = $1; } | VOID { $$ = "void"; } ;

func_def
    : func_ret_type ID LPAREN param_list_opt RPAREN
      { tac_emit_func(&taclist, $2); }
      LBRACE stmt_list RBRACE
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

stmt_list : stmt_list stmt | /* empty */ ;

stmt
    : decl_stmt
    | assign_stmt
    | if_stmt
    | while_stmt
    | for_stmt
    | return_stmt
    | printf_stmt
    | scanf_stmt
    | expr SEMICOLON
    | SEMICOLON
    ;

decl_stmt
    : decl_type ID SEMICOLON
      {
          if (sym_insert(&symtab, $2, $1, yyline) == -1) {
              fprintf(stderr, "Semantic Error (line %d): Variable '%s' already declared\n", yyline, $2);
              sem_errors++;
          }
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
      }
    ;

/*
 * IF statement — solved without %prec by making else_part a separate rule.
 * Bison's default shift preference resolves the dangling-else automatically.
 */
if_stmt
    : IF LPAREN expr RPAREN
      {
          char *lfalse = new_label();
          tac_emit_ifnot_goto(&taclist, $3, lfalse);
          push_label(lfalse);          /* L_false */
      }
      LBRACE stmt_list RBRACE
      else_part
    ;

else_part
    : ELSE
      {
          /* end of then-block: jump over else */
          char *lend   = new_label();
          tac_emit_goto(&taclist, lend);
          char *lfalse = pop_label();
          tac_emit_label(&taclist, lfalse);
          free(lfalse);
          push_label(lend);            /* L_end */
      }
      LBRACE stmt_list RBRACE
      {
          char *lend = pop_label();
          tac_emit_label(&taclist, lend);
          free(lend);
      }
    | /* no else */
      {
          char *lfalse = pop_label();
          tac_emit_label(&taclist, lfalse);
          free(lfalse);
      }
    ;

/* WHILE */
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
      }
      LBRACE stmt_list RBRACE
      {
          char *lend  = pop_label();
          char *lcond = pop_label();
          tac_emit_goto(&taclist, lcond);
          tac_emit_label(&taclist, lend);
          free(lend); free(lcond);
      }
    ;

/* FOR */
for_stmt
    : FOR LPAREN for_init SEMICOLON
      {
          char *lcond = new_label();
          tac_emit_label(&taclist, lcond);
          push_label(lcond);           /* idx 0: condition label */
      }
      expr SEMICOLON
      {
          char *lbody = new_label();
          char *lend  = new_label();
          tac_emit_if_goto(&taclist, $6, lbody);
          tac_emit_goto   (&taclist, lend);
          tac_emit_label  (&taclist, lbody);
          push_label(lend);            /* idx 1: end label */
      }
      for_update RPAREN
      {
          char *lend  = pop_label();   /* idx 1 */
          char *lcond = pop_label();   /* idx 0 */
          tac_emit_goto(&taclist, lcond);
          push_label(lend);
          free(lcond);
      }
      LBRACE stmt_list RBRACE
      {
          char *lend = pop_label();
          tac_emit_label(&taclist, lend);
          free(lend);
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

return_stmt
    : RETURN expr SEMICOLON { tac_emit_return(&taclist, $2); }
    | RETURN SEMICOLON       { tac_emit_return(&taclist, ""); }
    ;

printf_stmt : PRINTF LPAREN arg_list RPAREN SEMICOLON ;
scanf_stmt  : SCANF  LPAREN arg_list RPAREN SEMICOLON ;
arg_list    : arg_list COMMA expr | expr ;

expr
    : expr PLUS   expr  { char *t=new_temp(); tac_emit_binary(&taclist,t,$1,"+",$3);  $$=t; }
    | expr MINUS  expr  { char *t=new_temp(); tac_emit_binary(&taclist,t,$1,"-",$3);  $$=t; }
    | expr TIMES  expr  { char *t=new_temp(); tac_emit_binary(&taclist,t,$1,"*",$3);  $$=t; }
    | expr DIVIDE expr  { char *t=new_temp(); tac_emit_binary(&taclist,t,$1,"/",$3);  $$=t; }
    | expr EQ     expr  { char *t=new_temp(); tac_emit_binary(&taclist,t,$1,"==",$3); $$=t; }
    | expr NEQ    expr  { char *t=new_temp(); tac_emit_binary(&taclist,t,$1,"!=",$3); $$=t; }
    | expr LT     expr  { char *t=new_temp(); tac_emit_binary(&taclist,t,$1,"<",$3);  $$=t; }
    | expr GT     expr  { char *t=new_temp(); tac_emit_binary(&taclist,t,$1,">",$3);  $$=t; }
    | expr LEQ    expr  { char *t=new_temp(); tac_emit_binary(&taclist,t,$1,"<=",$3); $$=t; }
    | expr GEQ    expr  { char *t=new_temp(); tac_emit_binary(&taclist,t,$1,">=",$3); $$=t; }
    | expr AND    expr  { char *t=new_temp(); tac_emit_binary(&taclist,t,$1,"&&",$3); $$=t; }
    | expr OR     expr  { char *t=new_temp(); tac_emit_binary(&taclist,t,$1,"||",$3); $$=t; }
    | NOT expr          { char *t=new_temp(); tac_emit_binary(&taclist,t,"!",$2,"");  $$=t; }
    | MINUS expr %prec UMINUS
                        { char *t=new_temp(); tac_emit_binary(&taclist,t,"-",$2,"");  $$=t; }
    | LPAREN expr RPAREN { $$ = $2; }
    | ID
      {
          if (!sym_lookup(&symtab, $1)) {
              fprintf(stderr, "Semantic Error (line %d): Undeclared variable '%s'\n", yyline, $1);
              sem_errors++;
          }
          $$ = $1;
      }
    | INT_NUM      { char *b=malloc(20); sprintf(b,"%d",$1);        $$=b; }
    | FLOAT_NUM    { char *b=malloc(20); sprintf(b,"%.6f",$1);      $$=b; }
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

    printf("=== Mini C Compiler — Phase 2 ===\n");
    printf("Running lexical + syntax analysis...\n");

    if (yyparse() != 0) { fprintf(stderr, "Parsing failed.\n"); return 1; }

    printf("Parsing successful!\n");
    if (sem_errors > 0)
        fprintf(stderr, "\n%d semantic error(s) found.\n", sem_errors);
    else
        printf("Semantic analysis passed — no errors.\n");

    sym_print(&symtab);
    tac_print(&taclist);
    return (sem_errors > 0) ? 2 : 0;
}
