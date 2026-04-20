#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "tac.h"

void tac_init(TACList *tl) {
    tl->count       = 0;
    tl->temp_count  = 0;
    tl->label_count = 0;
}

char *tac_new_temp(TACList *tl, char *buf) {
    sprintf(buf, "t%d", tl->temp_count++);
    return buf;
}

char *tac_new_label(TACList *tl, char *buf) {
    sprintf(buf, "L%d", tl->label_count++);
    return buf;
}

/* Internal helper to add one instruction */
static void emit(TACList *tl, const char *op, const char *result,
                 const char *arg1, const char *arg2) {
    if (tl->count >= MAX_TAC) {
        fprintf(stderr, "TAC list overflow!\n");
        exit(1);
    }
    TACInstr *i = &tl->instrs[tl->count++];
    strncpy(i->op,     op     ? op     : "", MAX_OP_LEN  - 1);
    strncpy(i->result, result ? result : "", MAX_ARG_LEN - 1);
    strncpy(i->arg1,   arg1   ? arg1   : "", MAX_ARG_LEN - 1);
    strncpy(i->arg2,   arg2   ? arg2   : "", MAX_ARG_LEN - 1);
}

void tac_emit_binary(TACList *tl, const char *result,
                     const char *arg1, const char *op, const char *arg2) {
    emit(tl, op, result, arg1, arg2);
}

void tac_emit_assign(TACList *tl, const char *result, const char *arg1) {
    emit(tl, "=", result, arg1, "");
}

void tac_emit_label(TACList *tl, const char *label) {
    emit(tl, "label", label, "", "");
}

void tac_emit_goto(TACList *tl, const char *label) {
    emit(tl, "goto", label, "", "");
}

void tac_emit_if_goto(TACList *tl, const char *cond, const char *label) {
    emit(tl, "if", label, cond, "");
}

void tac_emit_ifnot_goto(TACList *tl, const char *cond, const char *label) {
    emit(tl, "ifnot", label, cond, "");
}

void tac_emit_func(TACList *tl, const char *fname) {
    emit(tl, "func", fname, "", "");
}

void tac_emit_return(TACList *tl, const char *val) {
    emit(tl, "return", val ? val : "", "", "");
}

/* Pretty-print the TAC */
void tac_print(TACList *tl) {
    printf("\n========== THREE ADDRESS CODE ==========\n");
    for (int i = 0; i < tl->count; i++) {
        TACInstr *ins = &tl->instrs[i];
        if (strcmp(ins->op, "nop") == 0) continue;

        if (strcmp(ins->op, "label") == 0) {
            printf("%s:\n", ins->result);
        } else if (strcmp(ins->op, "func") == 0) {
            printf("\n--- function %s ---\n", ins->result);
        } else if (strcmp(ins->op, "goto") == 0) {
            printf("    goto %s\n", ins->result);
        } else if (strcmp(ins->op, "if") == 0) {
            printf("    if %s goto %s\n", ins->arg1, ins->result);
        } else if (strcmp(ins->op, "ifnot") == 0) {
            printf("    ifnot %s goto %s\n", ins->arg1, ins->result);
        } else if (strcmp(ins->op, "return") == 0) {
            if (strlen(ins->result) > 0)
                printf("    return %s\n", ins->result);
            else
                printf("    return\n");
        } else if (strcmp(ins->op, "=") == 0) {
            printf("    %s = %s\n", ins->result, ins->arg1);
        } else {
            /* binary: result = arg1 op arg2 */
            printf("    %s = %s %s %s\n",
                   ins->result, ins->arg1, ins->op, ins->arg2);
        }
    }
    printf("=========================================\n\n");
}
