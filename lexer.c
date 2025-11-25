#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lexer.h"

#define MAX_BUFFER 1024

// Global variables for lexer state
static FILE *file;
static char buffer[MAX_BUFFER];
static char *currentToken;
static int endOfFile = 0;
static int lineNumber = 0;

// Arrays for token types
const char *keywords[] = {"int", "return", "char", "if", "else", "while", "for", "void", "float", "do", "switch", "case", "break", "default", "continue", "double", NULL};
const char *operators[] = {"+", "-", "*", "/", "=", ">", "<", "!", "&", "|", NULL};
const char *multiCharOperators[] = {"==", ">=", "<=", "!=", "&&", "||", "++", "--", NULL};
const char *symbols[] = {";", ",", "(", ")", "{", "}", "[", "]", ":", NULL};

// Function to determine token type
const char* getTokenType(char *token) {
    // Check keywords
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(token, keywords[i]) == 0) {
            return "KEYWORD";
        }
    }

    // Check operators
    for (int i = 0; operators[i] != NULL; i++) {
        if (strcmp(token, operators[i]) == 0) {
            return "OPERATOR";
        }
    }
    
    // Check for multi-char operators
    for (int i = 0; multiCharOperators[i] != NULL; i++) {
        if (strcmp(token, multiCharOperators[i]) == 0) {
            return "OPERATOR";
        }
    }

    // Check symbols
    for (int i = 0; symbols[i] != NULL; i++) {
        if (strcmp(token, symbols[i]) == 0) {
            return "SYMBOL";
        }
    }
    
    // Simple check for number (digits or float)
    int isNum = 1;
    int hasDot = 0;
    for (int i = 0; token[i] != '\0'; i++) {
        if (token[i] == '.') {
            if (hasDot) { isNum = 0; break; }
            hasDot = 1;
        } else if (token[i] < '0' || token[i] > '9') {
            isNum = 0;
            break;
        }
    }
    if (isNum) return "NUMBER";
    
    // Check for char literal
    if (token[0] == '\'' && token[strlen(token)-1] == '\'') return "CHAR_LITERAL";
    
    // Check for string literal (basic)
    if (token[0] == '"' && token[strlen(token)-1] == '"') return "STRING_LITERAL";
    
    return "IDENTIFIER";
}

void initLexer(const char *filename) {
    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open %s\n", filename);
        exit(1);
    }
    currentToken = NULL;
    endOfFile = 0;
    lineNumber = 0;
}

void closeLexer() {
    if (file != NULL) {
        fclose(file);
        file = NULL;
    }
}

Token getNextToken() {
    Token token = {NULL, NULL, 0};
    
    if (endOfFile) return token;

    // If currentToken is NULL, we need to read a new line or continue tokenizing the current line
    if (currentToken == NULL) {
        if (fgets(buffer, MAX_BUFFER, file)) {
            lineNumber++; // Increment line number
            buffer[strcspn(buffer, "\n")] = 0; // Remove newline
            if (strlen(buffer) == 0) {
                 // Empty line, recurse to get next token
                 return getNextToken();
            }
            currentToken = strtok(buffer, " \t\n");
        } else {
            endOfFile = 1;
            return token;
        }
    } else {
        currentToken = strtok(NULL, " \t\n");
    }

    // If strtok returns NULL, we finished the line, read next line
    if (currentToken == NULL) {
        return getNextToken();
    }

    // Using malloc and strcpy instead of strdup
    token.value = (char *)malloc(strlen(currentToken) + 1);
    if (token.value != NULL) {
        strcpy(token.value, currentToken);
    }
    token.type = getTokenType(currentToken);
    token.line = lineNumber;
    
    return token;
}