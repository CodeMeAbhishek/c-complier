#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symbol_table.h"

void initSymbolTable(SymbolTable *table) {
    table->count = 0;
}

int addSymbol(SymbolTable *table, char *name, char *type, int line) {
    if (table->count >= MAX_SYMBOLS) {
        printf("Error: Symbol table full\n");
        return 0;
    }
    
    // Check if symbol already exists
    if (lookupSymbol(table, name) != NULL) {
        return -1; // Duplicate
    }
    
    table->symbols[table->count].name = (char *)malloc(strlen(name) + 1);
    table->symbols[table->count].type = (char *)malloc(strlen(type) + 1);
    
    if (table->symbols[table->count].name && table->symbols[table->count].type) {
        strcpy(table->symbols[table->count].name, name);
        strcpy(table->symbols[table->count].type, type);
        table->symbols[table->count].line = line;
        table->count++;
        return 1; // Success
    }
    
    return 0; // Allocation failure
}

Symbol* lookupSymbol(SymbolTable *table, char *name) {
    for (int i = 0; i < table->count; i++) {
        if (strcmp(table->symbols[i].name, name) == 0) {
            return &table->symbols[i];
        }
    }
    return NULL;
}

void freeSymbolTable(SymbolTable *table) {
    for (int i = 0; i < table->count; i++) {
        free(table->symbols[i].name);
        free(table->symbols[i].type);
    }
    table->count = 0;
}

void printSymbolTable(SymbolTable *table) {
    printf("\n--- Symbol Table ---\n");
    printf("%-20s %-10s %-5s\n", "Name", "Type", "Line");
    printf("----------------------------------------\n");
    for (int i = 0; i < table->count; i++) {
        printf("%-20s %-10s %-5d\n", table->symbols[i].name, table->symbols[i].type, table->symbols[i].line);
    }
    printf("----------------------------------------\n\n");
}
