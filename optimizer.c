#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "optimizer.h"
#include "tac.h"

/* ── helpers ────────────────────────────────────────────────────── */

/* Returns 1 if the string is a numeric constant (int or float) */
static int is_number(const char *s) {
    if (!s || *s == '\0') return 0;
    int i = 0;
    if (s[i] == '-') i++;
    int digits = 0;
    for (; s[i]; i++) {
        if (isdigit(s[i])) { digits++; continue; }
        if (s[i] == '.')   { continue; }
        return 0;
    }
    return digits > 0;
}

/* Evaluate a binary operation on two numeric constants */
static int eval_const(const char *a1, const char *op, const char *a2,
                       double *result) {
    if (!is_number(a1) || !is_number(a2)) return 0;
    double v1 = atof(a1);
    double v2 = atof(a2);

    if      (strcmp(op, "+")  == 0) *result = v1 + v2;
    else if (strcmp(op, "-")  == 0) *result = v1 - v2;
    else if (strcmp(op, "*")  == 0) *result = v1 * v2;
    else if (strcmp(op, "/")  == 0) {
        if (v2 == 0) return 0;   /* avoid divide by zero */
        *result = v1 / v2;
    }
    else if (strcmp(op, "==") == 0) *result = (v1 == v2) ? 1 : 0;
    else if (strcmp(op, "!=") == 0) *result = (v1 != v2) ? 1 : 0;
    else if (strcmp(op, "<")  == 0) *result = (v1 <  v2) ? 1 : 0;
    else if (strcmp(op, ">")  == 0) *result = (v1 >  v2) ? 1 : 0;
    else if (strcmp(op, "<=") == 0) *result = (v1 <= v2) ? 1 : 0;
    else if (strcmp(op, ">=") == 0) *result = (v1 >= v2) ? 1 : 0;
    else return 0;

    return 1;
}

/* ── PASS 1: Constant Folding ───────────────────────────────────── */
/*
 * For every binary instruction  result = arg1 op arg2
 * where BOTH arg1 and arg2 are numeric constants:
 *   evaluate at compile time → replace with  result = <value>
 *
 * Also propagates: if we just folded  t0 = 5,
 * replace later uses of t0 with 5 (copy propagation of constants).
 */
static void constant_folding(TACList *tl) {
    /* simple map: temp name → constant string value */
    #define MAP_SIZE 200
    char map_name [MAP_SIZE][32];
    char map_value[MAP_SIZE][32];
    int  map_count = 0;

    auto const char *lookup_const(const char *name) {
        for (int i = 0; i < map_count; i++)
            if (strcmp(map_name[i], name) == 0)
                return map_value[i];
        return NULL;
    }

    auto void store_const(const char *name, const char *val) {
        for (int i = 0; i < map_count; i++) {
            if (strcmp(map_name[i], name) == 0) {
                strncpy(map_value[i], val, 31);
                return;
            }
        }
        if (map_count < MAP_SIZE) {
            strncpy(map_name [map_count], name, 31);
            strncpy(map_value[map_count], val,  31);
            map_count++;
        }
    }

    for (int i = 0; i < tl->count; i++) {
        TACInstr *ins = &tl->instrs[i];

        /* substitute known constants into arg1 and arg2 */
        const char *v1 = lookup_const(ins->arg1);
        const char *v2 = lookup_const(ins->arg2);
        if (v1) strncpy(ins->arg1, v1, MAX_ARG_LEN - 1);
        if (v2) strncpy(ins->arg2, v2, MAX_ARG_LEN - 1);

        /* try to fold */
        if (strcmp(ins->op, "=") == 0 && is_number(ins->arg1)) {
            /* simple assignment of a constant — record it */
            store_const(ins->result, ins->arg1);
            continue;
        }

        double res;
        if (eval_const(ins->arg1, ins->op, ins->arg2, &res)) {
            /* fold: turn  result = arg1 op arg2  into  result = <res> */
            char folded[32];
            /* use integer if result is whole number */
            if (res == (long long)res)
                snprintf(folded, sizeof(folded), "%lld", (long long)res);
            else
                snprintf(folded, sizeof(folded), "%.6g", res);

            strncpy(ins->op,   "=",    MAX_OP_LEN  - 1);
            strncpy(ins->arg1, folded, MAX_ARG_LEN - 1);
            ins->arg2[0] = '\0';

            store_const(ins->result, folded);
        }
    }
}

/* ── PASS 2: Dead Code Elimination ─────────────────────────────── */
/*
 * Mark any instruction as dead (remove it) if:
 *   a) It computes a temp variable (t0, t1, ...) that is NEVER used
 *      anywhere else in the TAC list.
 *   b) It is an unconditional goto followed by a label that is never
 *      jumped to (unreachable code after goto).
 *
 * We mark dead instructions by setting op = "nop" and clearing fields.
 * tac_print already skips "nop" instructions.
 */
static void dead_code_elimination(TACList *tl) {

    /* --- remove unused temporaries --- */
    for (int i = 0; i < tl->count; i++) {
        TACInstr *def = &tl->instrs[i];

        /* only consider instructions that define a temp (tN) */
        if (def->result[0] != 't' || !isdigit(def->result[1])) continue;
        if (strcmp(def->op, "label") == 0 ||
            strcmp(def->op, "func")  == 0) continue;

        /* check if result is used anywhere */
        int used = 0;
        for (int j = 0; j < tl->count && !used; j++) {
            if (j == i) continue;
            TACInstr *u = &tl->instrs[j];
            if (strcmp(u->arg1,   def->result) == 0) used = 1;
            if (strcmp(u->arg2,   def->result) == 0) used = 1;
            if (strcmp(u->result, def->result) == 0 && j != i) {
                /* re-defined — the original def is dead */
                if (j > i) { used = 0; break; }
            }
        }

        if (!used) {
            /* mark as nop */
            strncpy(def->op, "nop", MAX_OP_LEN - 1);
            def->result[0] = '\0';
            def->arg1  [0] = '\0';
            def->arg2  [0] = '\0';
        }
    }

    /* --- remove unreachable code after unconditional goto --- */
    for (int i = 0; i < tl->count - 1; i++) {
        if (strcmp(tl->instrs[i].op, "goto") != 0) continue;

        /* instructions after goto until next label are unreachable */
        int j = i + 1;
        while (j < tl->count &&
               strcmp(tl->instrs[j].op, "label") != 0 &&
               strcmp(tl->instrs[j].op, "func")  != 0) {
            strncpy(tl->instrs[j].op, "nop", MAX_OP_LEN - 1);
            tl->instrs[j].result[0] = '\0';
            tl->instrs[j].arg1  [0] = '\0';
            tl->instrs[j].arg2  [0] = '\0';
            j++;
        }
    }
}

/* ── public API ─────────────────────────────────────────────────── */

void optimize(TACList *tl) {
    constant_folding(tl);
    dead_code_elimination(tl);
}

void optimizer_print_comparison(TACList *original, TACList *optimized) {
    printf("\n========== OPTIMIZATION REPORT ==========\n");

    int folded = 0, eliminated = 0;
    for (int i = 0; i < original->count; i++) {
        TACInstr *orig = &original->instrs[i];
        TACInstr *opt  = &optimized->instrs[i];

        if (strcmp(opt->op, "nop") == 0 &&
            strcmp(orig->op, "nop") != 0) {
            eliminated++;
            printf("  [ELIMINATED] ");
            /* print original */
            if (strcmp(orig->op, "=") == 0)
                printf("%s = %s", orig->result, orig->arg1);
            else if (strcmp(orig->op, "if") == 0)
                printf("if %s goto %s", orig->arg1, orig->result);
            else if (strcmp(orig->op, "ifnot") == 0)
                printf("ifnot %s goto %s", orig->arg1, orig->result);
            else if (strcmp(orig->op, "goto") == 0)
                printf("goto %s", orig->result);
            else
                printf("%s = %s %s %s", orig->result, orig->arg1,
                       orig->op, orig->arg2);
            printf("\n");
        } else if (strcmp(orig->op, opt->op) != 0 ||
                   strcmp(orig->arg1, opt->arg1) != 0) {
            folded++;
            printf("  [FOLDED]     ");
            if (strcmp(orig->op, "ifnot") == 0)
                printf("ifnot %s goto %s  -->  ifnot %s goto %s\n", orig->arg1, orig->result, opt->arg1, opt->result);
            else if (strcmp(orig->op, "if") == 0)
                printf("if %s goto %s  -->  if %s goto %s\n", orig->arg1, orig->result, opt->arg1, opt->result);
            else if (strcmp(orig->op, "=") == 0)
                printf("%s = %s  -->  %s = %s\n", orig->result, orig->arg1, opt->result, opt->arg1);
            else
                printf("%s = %s %s %s  -->  %s = %s\n", orig->result, orig->arg1,
                       orig->op, orig->arg2, opt->result, opt->arg1);
        }
    }

    if (folded == 0 && eliminated == 0)
        printf("  No optimizations applied (no constant expressions found).\n");
    else {
        printf("\n  Constants folded  : %d\n", folded);
        printf("  Instructions removed : %d\n", eliminated);
    }
    printf("=========================================\n\n");
}
