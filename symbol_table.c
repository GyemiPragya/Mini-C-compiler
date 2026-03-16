#include <stdio.h>
#include <string.h>
#include "symbol_table.h"

/* Initialize (clear) the symbol table */
void sym_init(SymbolTable *st) {
    st->count = 0;
}

/*
 * Insert a new symbol.
 * Returns  0 on success.
 * Returns -1 if the symbol is already declared (duplicate).
 * Returns -2 if the table is full.
 */
int sym_insert(SymbolTable *st, const char *name, const char *type, int line) {
    if (st->count >= MAX_SYMBOLS) return -2;

    /* Check for duplicate */
    for (int i = 0; i < st->count; i++) {
        if (strcmp(st->entries[i].name, name) == 0) {
            return -1; /* duplicate */
        }
    }

    strncpy(st->entries[st->count].name,  name,  MAX_NAME_LEN - 1);
    strncpy(st->entries[st->count].type,  type,  MAX_TYPE_LEN - 1);
    st->entries[st->count].line_declared  = line;
    st->entries[st->count].is_initialized = 0;
    st->count++;
    return 0;
}

/*
 * Look up a symbol by name.
 * Returns pointer to Symbol if found, NULL otherwise.
 */
Symbol *sym_lookup(SymbolTable *st, const char *name) {
    for (int i = 0; i < st->count; i++) {
        if (strcmp(st->entries[i].name, name) == 0) {
            return &st->entries[i];
        }
    }
    return NULL;
}

/* Pretty-print the symbol table */
void sym_print(SymbolTable *st) {
    printf("\n========== SYMBOL TABLE ==========\n");
    printf("%-20s %-10s %-10s %-12s\n", "Name", "Type", "Line", "Initialized");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < st->count; i++) {
        printf("%-20s %-10s %-10d %-12s\n",
               st->entries[i].name,
               st->entries[i].type,
               st->entries[i].line_declared,
               st->entries[i].is_initialized ? "Yes" : "No");
    }
    printf("==================================\n\n");
}
