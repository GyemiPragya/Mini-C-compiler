#ifndef CODEGEN_H
#define CODEGEN_H

#include "tac.h"

/*
 * Generate assembly-like target code from the (optimized) TAC list.
 * Prints directly to stdout.
 *
 * Register set: R0 – R7  (general purpose)
 * Instructions:
 *   LOAD  Rn, var/const   — load variable or constant into register
 *   STORE var, Rn         — store register value into variable
 *   ADD   Rn, Ra, Rb      — Rn = Ra + Rb
 *   SUB   Rn, Ra, Rb      — Rn = Ra - Rb
 *   MUL   Rn, Ra, Rb      — Rn = Ra * Rb
 *   DIV   Rn, Ra, Rb      — Rn = Ra / Rb
 *   CMP   Ra, Rb          — compare Ra and Rb (sets flags)
 *   JEQ   label           — jump if equal
 *   JNE   label           — jump if not equal
 *   JLT   label           — jump if less than
 *   JGT   label           — jump if greater than
 *   JLE   label           — jump if less or equal
 *   JGE   label           — jump if greater or equal
 *   JMP   label           — unconditional jump
 *   RET   Rn              — return value in Rn
 *   RET                   — return void
 *   FUNC  name            — function entry marker
 *   LABEL name            — label marker
 */
void codegen(TACList *tl);

#endif /* CODEGEN_H */
