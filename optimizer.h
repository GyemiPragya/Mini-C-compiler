#ifndef OPTIMIZER_H
#define OPTIMIZER_H

#include "tac.h"

/*
 * Run all optimizations on the TAC list.
 * Modifies tl in-place.
 * Call this after TAC generation, before code generation.
 */
void optimize(TACList *tl);

/*
 * Print a comparison: original vs optimized.
 * Pass the original copy and the optimized list.
 */
void optimizer_print_comparison(TACList *original, TACList *optimized);

#endif /* OPTIMIZER_H */
