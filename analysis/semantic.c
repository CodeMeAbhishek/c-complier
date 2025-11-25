#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "semantic.h"
#include "symbol_table.h"
#include "lexer.h"

// Helper to check if a string is a data type
int isDataType(const char *str) {
    // Handle pointer types like char*
    char clean[50];
    strcpy(clean, str);
    int len = strlen(clean);
    if (len > 0 && clean[len-1] == '*') clean[len-1] = '\0';
    
    return (strcmp(clean, "int") == 0 || 
            strcmp(clean, "float") == 0 || 
            strcmp(clean, "char") == 0 || 
            strcmp(clean, "double") == 0 || 
            strcmp(clean, "void") == 0);
}

// Helper to check if a string is a control keyword
int isKeyword(const char *str) {
    return (strcmp(str, "if") == 0 || strcmp(str, "else") == 0 || 
            strcmp(str, "for") == 0 || strcmp(str, "while") == 0 || 
            strcmp(str, "do") == 0 || strcmp(str, "switch") == 0 || 
            strcmp(str, "case") == 0 || strcmp(str, "default") == 0 || 
            strcmp(str, "break") == 0 || strcmp(str, "continue") == 0 || 
            strcmp(str, "return") == 0);
}

void performSemanticAnalysis(const char *filename) {
    printf("Starting Semantic Analysis for %s...\n", filename);
    
    initLexer(filename);
    SymbolTable symbolTable;
    initSymbolTable(&symbolTable);
    
    Token token;
    Token prevToken = {NULL, NULL, 0};
    char *currentDataType = NULL;
    int errorCount = 0;
    
    int inDeclaration = 0;
    int inInitialization = 0;
    int inBlockComment = 0;
    
    token = getNextToken();
    
    while (token.value != NULL) {
        // --- Comment Handling ---
        if (inBlockComment) {
            if (strstr(token.value, "*/")) {
                inBlockComment = 0;
            }
            token = getNextToken();
            continue;
        }
        
        if (strncmp(token.value, "/*", 2) == 0) {
            inBlockComment = 1;
            if (strstr(token.value, "*/")) inBlockComment = 0; // Handle /* comment */ in one token
            token = getNextToken();
            continue;
        }
        
        if (strncmp(token.value, "//", 2) == 0) {
            int commentLine = token.line;
            while (token.value != NULL && token.line == commentLine) {
                if (token.value) free(token.value);
                token = getNextToken();
            }
            continue;
        }
        
        // --- Preprocessor Handling ---
        if (token.value[0] == '#') {
            // Check for #define
            if (strcmp(token.value, "#define") == 0) {
                // Next token is name
                Token nameToken = getNextToken();
                if (nameToken.value) {
                    addSymbol(&symbolTable, nameToken.value, "MACRO", token.line);
                    if (nameToken.value) free(nameToken.value);
                }
            }
            
            // Skip rest of preprocessor line
            int ppLine = token.line;
            while (token.value != NULL && token.line == ppLine) {
                if (token.value) free(token.value);
                token = getNextToken();
            }
            continue;
        }

        // --- State Management ---
        if (strcmp(token.value, ";") == 0) {
            inDeclaration = 0;
            inInitialization = 0;
            if (currentDataType) { free(currentDataType); currentDataType = NULL; }
        }
        else if (strcmp(token.value, ",") == 0) {
            if (inDeclaration) inInitialization = 0; // Back to declaration after comma
        }
        else if (strcmp(token.value, "=") == 0) {
            if (inDeclaration) inInitialization = 1; // Start initialization
        }
        
        // --- 1. Variable Declaration Check ---
        // Check isDataType even if not KEYWORD, to handle loose lexer or pointers
        if (isDataType(token.value)) {
            if (currentDataType) free(currentDataType);
            currentDataType = (char *)malloc(strlen(token.value) + 1);
            strcpy(currentDataType, token.value);
            inDeclaration = 1;
            inInitialization = 0;
        } 
        else if (strcmp(token.type, "IDENTIFIER") == 0) {
            // Ignore literals/numbers/keywords
            if ((token.value[0] >= '0' && token.value[0] <= '9') || 
                token.value[0] == '\'' || token.value[0] == '"' || 
                isKeyword(token.value)) {
                // Ignore
            }
            else {
                char cleanName[100];
                strcpy(cleanName, token.value);
                // Clean punctuation
                int len = strlen(cleanName);
                int hasSemi = 0;
                while (len > 0 && (cleanName[len-1] == ';' || cleanName[len-1] == ',' || 
                                   cleanName[len-1] == ')' || cleanName[len-1] == ']' ||
                                   cleanName[len-1] == ':' || cleanName[len-1] == '[' || 
                                   cleanName[len-1] == '(' || cleanName[len-1] == '+' || 
                                   cleanName[len-1] == '-' || cleanName[len-1] == '*')) {
                    if (cleanName[len-1] == ';') hasSemi = 1;
                    cleanName[len-1] = '\0';
                    len--;
                }
                // Handle internal punctuation
                char *bracket = strchr(cleanName, '['); if (bracket) *bracket = '\0';
                char *paren = strchr(cleanName, '('); if (paren) *paren = '\0';
                
                // Handle * prefix (pointer) and ++/-- prefix
                char *realName = cleanName;
                while (*realName == '*' || *realName == '&' || *realName == '+' || *realName == '-') realName++;

                if (strlen(realName) > 0 && !isKeyword(realName)) {
                    if (inDeclaration && !inInitialization) {
                        // DECLARATION
                        int result = addSymbol(&symbolTable, realName, currentDataType, token.line);
                        if (result == -1) {
                            // Duplicate - warn but don't fail (due to lack of scope support)
                            printf("Semantic Warning: Duplicate declaration of '%s' at line %d\n", realName, token.line);
                            // errorCount++; 
                        }
                    } else {
                        // USAGE (or Initialization)
                        Symbol *sym = lookupSymbol(&symbolTable, realName);
                        if (sym == NULL) {
                            printf("Semantic Error: Variable '%s' used at line %d but not declared.\n", realName, token.line);
                            errorCount++;
                        }
                    }
                }
                
                if (hasSemi || strchr(token.value, ';')) {
                    inDeclaration = 0;
                    inInitialization = 0;
                    if (currentDataType) { free(currentDataType); currentDataType = NULL; }
                }
            }
        }
        
        // --- Type Check (Simplified) ---
        if (strcmp(token.value, "=") == 0 && prevToken.value) {
             // Check LHS type
             // ...
        }
        
        if (prevToken.value) free(prevToken.value);
        prevToken.value = (char *)malloc(strlen(token.value) + 1);
        strcpy(prevToken.value, token.value);
        prevToken.type = token.type;
        prevToken.line = token.line;
        
        if (token.value) free(token.value);
        token = getNextToken();
    }
    
    printSymbolTable(&symbolTable);
    
    if (errorCount == 0) {
        printf("Semantic Analysis Passed: No errors.\n");
    } else {
        printf("Semantic Analysis Failed: Found %d errors.\n", errorCount);
    }
    
    freeSymbolTable(&symbolTable);
    closeLexer();
}
