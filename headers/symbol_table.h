#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#define MAX_SYMBOLS 1000

typedef struct {
    char *name;
    char *type;
    int line;
} Symbol;

typedef struct {
    Symbol symbols[MAX_SYMBOLS];
    int count;
} SymbolTable;

void initSymbolTable(SymbolTable *table);
int addSymbol(SymbolTable *table, char *name, char *type, int line);
Symbol* lookupSymbol(SymbolTable *table, char *name);
void freeSymbolTable(SymbolTable *table);
void printSymbolTable(SymbolTable *table);

#endif
