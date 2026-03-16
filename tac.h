#ifndef TAC_H
#define TAC_H

#define MAX_TAC     500
#define MAX_OP_LEN  8
#define MAX_ARG_LEN 32

/*
 * A single TAC instruction:
 *   result = arg1 op arg2
 * For unary / assignment:
 *   result = arg1          (op = "=")
 * For labels:
 *   op = "label", result = label name
 * For jumps:
 *   op = "goto",  result = label name
 * For conditional:
 *   op = "if",    arg1 = condition var, result = label
 * For function markers:
 *   op = "func",  result = function name
 */
typedef struct {
    char op    [MAX_OP_LEN];
    char result[MAX_ARG_LEN];
    char arg1  [MAX_ARG_LEN];
    char arg2  [MAX_ARG_LEN];
} TACInstr;

/* TAC list */
typedef struct {
    TACInstr instrs[MAX_TAC];
    int count;
    int temp_count;   /* next temp variable index */
    int label_count;  /* next label index */
} TACList;

/* Functions */
void  tac_init(TACList *tl);
char *tac_new_temp(TACList *tl, char *buf);   /* e.g. t0, t1, t2 ... */
char *tac_new_label(TACList *tl, char *buf);  /* e.g. L0, L1, L2 ... */

void  tac_emit_binary (TACList *tl, const char *result, const char *arg1,
                       const char *op, const char *arg2);
void  tac_emit_assign (TACList *tl, const char *result, const char *arg1);
void  tac_emit_label  (TACList *tl, const char *label);
void  tac_emit_goto   (TACList *tl, const char *label);
void  tac_emit_if_goto(TACList *tl, const char *cond,  const char *label);
void  tac_emit_ifnot_goto(TACList *tl, const char *cond, const char *label);
void  tac_emit_func   (TACList *tl, const char *fname);
void  tac_emit_return (TACList *tl, const char *val);   /* val may be "" */

void  tac_print(TACList *tl);

#endif /* TAC_H */
