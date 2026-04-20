#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdarg.h>
#include "codegen.h"
#include "tac.h"

/* ── number check helper ─────────────────────────────────────── */
int is_number_cg(const char *s) {
    if (!s || !*s) return 0;
    int i = 0;
    if (s[i] == '-') i++;
    int d = 0;
    for (; s[i]; i++) {
        if (isdigit(s[i])) { d++; continue; }
        if (s[i] == '.')   continue;
        return 0;
    }
    return d > 0;
}

/* ── simple register allocator ──────────────────────────────── */
#define NUM_REGS 8

typedef struct {
    char occupant[MAX_ARG_LEN];
    int  in_use;
} Reg;

static Reg regs[NUM_REGS];
static int next_reg = 0;

static void reg_init(void) {
    for (int i = 0; i < NUM_REGS; i++) {
        regs[i].occupant[0] = '\0';
        regs[i].in_use = 0;
    }
    next_reg = 0;
}

static int reg_find(const char *name) {
    for (int i = 0; i < NUM_REGS; i++)
        if (regs[i].in_use && strcmp(regs[i].occupant, name) == 0)
            return i;
    return -1;
}

static int reg_alloc(const char *name) {
    int r = next_reg % NUM_REGS;
    next_reg++;
    regs[r].in_use = 1;
    strncpy(regs[r].occupant, name, MAX_ARG_LEN - 1);
    return r;
}

/* ── emit one instruction line ───────────────────────────────── */
static void emit_line(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    printf("    ");
    vprintf(fmt, args);
    printf("\n");
    va_end(args);
}

/* ensure 'name' is in a register, loading it if needed */
static int ensure_in_reg(const char *name) {
    int r = reg_find(name);
    if (r >= 0) return r;
    r = reg_alloc(name);
    if (is_number_cg(name))
        emit_line("LOAD  R%d, #%s", r, name);
    else
        emit_line("LOAD  R%d, %s",  r, name);
    return r;
}

/* map relational op to jump instruction (jump when condition is FALSE) */
static const char *op_to_jmp_false(const char *op) {
    if (strcmp(op, "==") == 0) return "JNE";
    if (strcmp(op, "!=") == 0) return "JEQ";
    if (strcmp(op, "<")  == 0) return "JGE";
    if (strcmp(op, ">")  == 0) return "JLE";
    if (strcmp(op, "<=") == 0) return "JGT";
    if (strcmp(op, ">=") == 0) return "JLT";
    return "JEQ";
}

/* ── main code generator ─────────────────────────────────────── */
void codegen(TACList *tl) {
    printf("\n========== TARGET CODE (Assembly-like) ==========\n");

    reg_init();

    for (int i = 0; i < tl->count; i++) {
        TACInstr *ins = &tl->instrs[i];

        /* skip nops */
        if (strcmp(ins->op, "nop") == 0) continue;

        /* ── function marker ── */
        if (strcmp(ins->op, "func") == 0) {
            printf("\n%s:\n", ins->result);
            reg_init();
            continue;
        }

        /* ── label ── */
        if (strcmp(ins->op, "label") == 0) {
            printf("%s:\n", ins->result);
            continue;
        }

        /* ── unconditional goto ── */
        if (strcmp(ins->op, "goto") == 0) {
            emit_line("JMP   %s", ins->result);
            continue;
        }

        /* ── return ── */
        if (strcmp(ins->op, "return") == 0) {
            if (strlen(ins->result) > 0) {
                int r = ensure_in_reg(ins->result);
                emit_line("RET   R%d", r);
            } else {
                emit_line("RET");
            }
            reg_init();
            continue;
        }

        /* ── conditional jump ── */
        if (strcmp(ins->op, "ifnot") == 0 || strcmp(ins->op, "if") == 0) {
            const char *cond  = ins->arg1;
            const char *label = ins->result;
            int emitted = 0;

            /* look back for the instruction that computed cond */
            for (int j = i - 1; j >= 0 && !emitted; j--) {
                TACInstr *prev = &tl->instrs[j];
                if (strcmp(prev->result, cond) != 0) continue;
                if (strcmp(prev->op, "==") == 0 || strcmp(prev->op, "!=") == 0 ||
                    strcmp(prev->op, "<")  == 0 || strcmp(prev->op, ">")  == 0 ||
                    strcmp(prev->op, "<=") == 0 || strcmp(prev->op, ">=") == 0) {
                    int ra = ensure_in_reg(prev->arg1);
                    int rb = ensure_in_reg(prev->arg2);
                    emit_line("CMP   R%d, R%d", ra, rb);
                    if (strcmp(ins->op, "ifnot") == 0) {
                        emit_line("%-6s%s", op_to_jmp_false(prev->op), label);
                    } else {
                        /* if-true: invert the jump */
                        const char *jmp = op_to_jmp_false(prev->op);
                        if      (strcmp(jmp,"JNE")==0) jmp="JEQ";
                        else if (strcmp(jmp,"JEQ")==0) jmp="JNE";
                        else if (strcmp(jmp,"JGE")==0) jmp="JLT";
                        else if (strcmp(jmp,"JLT")==0) jmp="JGE";
                        else if (strcmp(jmp,"JGT")==0) jmp="JLE";
                        else if (strcmp(jmp,"JLE")==0) jmp="JGT";
                        emit_line("%-6s%s", jmp, label);
                    }
                    emitted = 1;
                }
                break;
            }

            if (!emitted) {
                int r = ensure_in_reg(cond);
                emit_line("CMP   R%d, #0", r);
                emit_line("%s   %s",
                    strcmp(ins->op,"ifnot") == 0 ? "JEQ  " : "JNE  ", label);
            }
            continue;
        }

        /* ── simple assignment ── */
        if (strcmp(ins->op, "=") == 0) {
            int r = reg_alloc(ins->result);
            if (is_number_cg(ins->arg1))
                emit_line("LOAD  R%d, #%s", r, ins->arg1);
            else
                emit_line("LOAD  R%d, %s",  r, ins->arg1);
            emit_line("STORE %s, R%d", ins->result, r);
            continue;
        }

        /* ── arithmetic binary ops ── */
        if (strcmp(ins->op,"+") == 0 || strcmp(ins->op,"-") == 0 ||
            strcmp(ins->op,"*") == 0 || strcmp(ins->op,"/") == 0) {
            int ra = ensure_in_reg(ins->arg1);
            int rb = ensure_in_reg(ins->arg2);
            int rc = reg_alloc(ins->result);
            const char *instr =
                strcmp(ins->op,"+") == 0 ? "ADD  " :
                strcmp(ins->op,"-") == 0 ? "SUB  " :
                strcmp(ins->op,"*") == 0 ? "MUL  " : "DIV  ";
            emit_line("%s R%d, R%d, R%d", instr, rc, ra, rb);
            emit_line("STORE %s, R%d", ins->result, rc);
            continue;
        }

        /* ── relational ops (result stored, used by ifnot later) ── */
        if (strcmp(ins->op,"==") == 0 || strcmp(ins->op,"!=") == 0 ||
            strcmp(ins->op,"<")  == 0 || strcmp(ins->op,">")  == 0 ||
            strcmp(ins->op,"<=") == 0 || strcmp(ins->op,">=") == 0) {
            int ra = ensure_in_reg(ins->arg1);
            int rb = ensure_in_reg(ins->arg2);
            int rc = reg_alloc(ins->result);
            emit_line("CMP   R%d, R%d", ra, rb);
            emit_line("STORE %s, R%d", ins->result, rc);
            continue;
        }
    }

    printf("=================================================\n\n");
}
