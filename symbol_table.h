#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#define MAX_SYMBOLS 200
#define MAX_NAME_LEN 64
#define MAX_TYPE_LEN 16

/* Symbol table entry */
typedef struct {
    char name[MAX_NAME_LEN];
    char type[MAX_TYPE_LEN];   /* int, float, char */
    int  line_declared;
    int  is_initialized;
} Symbol;

/* Symbol table */
typedef struct {
    Symbol entries[MAX_SYMBOLS];
    int count;
} SymbolTable;

/* Functions */
void   sym_init(SymbolTable *st);
int    sym_insert(SymbolTable *st, const char *name, const char *type, int line);
Symbol *sym_lookup(SymbolTable *st, const char *name);
void   sym_print(SymbolTable *st);

#endif /* SYMBOL_TABLE_H */
