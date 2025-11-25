#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lexer.h"
#include "stack.h"
#include "parser.h"

// Helper to check if line contains control statement
int isControl(Token *tokens, int count) {
    for (int i = 0; i < count; i++) {
        if (strcmp(tokens[i].value, "if") == 0 || 
            strcmp(tokens[i].value, "else") == 0 || 
            strcmp(tokens[i].value, "for") == 0 || 
            strcmp(tokens[i].value, "while") == 0 ||
            strcmp(tokens[i].value, "do") == 0 ||
            strcmp(tokens[i].value, "switch") == 0 ||
            strcmp(tokens[i].value, "case") == 0 ||
            strcmp(tokens[i].value, "default") == 0 ||
            strcmp(tokens[i].value, "default:") == 0) {
            return 1;
        }
    }
    return 0;
}

// Helper to check if line looks like a function definition/prototype
int isFunction(Token *tokens, int count) {
    // Heuristic: Type + ID + ( ... )
    // Or just contains ( and ) and { or ;
    // Simplified: if it has ( and ) and is not control, might be function.
    // But we want to exclude function calls from "missing semicolon" check? 
    // No, function calls need semicolons.
    // Function definitions (with {) do NOT need semicolons.
    // Function prototypes (with ;) DO need semicolons.
    
    // So we only care if it's a function DEFINITION (ends with { or has {).
    for (int i = 0; i < count; i++) {
        if (strstr(tokens[i].value, "{")) return 1;
    }
    return 0;
}

void checkSyntax(const char *filename) {
    printf("Checking syntax for file: %s\n", filename);
    
    initLexer(filename);
    Stack stack;
    initStack(&stack);
    
    Token currentLineTokens[100]; // Buffer for tokens in current line
    int tokenCount = 0;
    int currentLine = 1;
    int errors = 0;
    
    Token token = getNextToken();
    
    while (token.value != NULL) {
        // If line number changed, analyze the previous line
        if (token.line > currentLine) {
            // Analyze accumulated tokens for the previous line(s)
            if (tokenCount > 0) {
                int hasBrace = 0;
                int hasSemi = 0;
                
                for (int i = 0; i < tokenCount; i++) {
                    if (strstr(currentLineTokens[i].value, "{") || 
                        strstr(currentLineTokens[i].value, "}")) {
                        hasBrace = 1;
                    }
                    if (strstr(currentLineTokens[i].value, ";")) {
                        hasSemi = 1;
                    }
                }
                
                if (!hasBrace && !isControl(currentLineTokens, tokenCount)) {
                    // Check for preprocessor directive (starts with #)
                    int isPreprocessor = 0;
                    if (strncmp(currentLineTokens[0].value, "#", 1) == 0) isPreprocessor = 1;
                    
                    // Ignore comments
                    int isComment = 0;
                    if (strncmp(currentLineTokens[0].value, "//", 2) == 0 || 
                        strncmp(currentLineTokens[0].value, "/*", 2) == 0 ||
                        strncmp(currentLineTokens[0].value, "*", 1) == 0) isComment = 1;

                    if (!isPreprocessor && !isComment && !hasSemi) {
                        printf("Error: Missing semicolon at line %d\n", currentLine);
                        errors++;
                    }
                }
            }
            
            // Reset for new line
            for (int i=0; i<tokenCount; i++) {
                if (currentLineTokens[i].value) free(currentLineTokens[i].value);
            }
            tokenCount = 0;
            currentLine = token.line;
        }
        
        // Process current token for Delimiter Stack
        if (strstr(token.value, "{") || strstr(token.value, "(")) {
            char *val = token.value;
            for (int i = 0; val[i] != '\0'; i++) {
                if (val[i] == '{' || val[i] == '(') {
                    char str[2] = {val[i], '\0'};
                    push(&stack, str, "DELIMITER", token.line);
                } else if (val[i] == '}' || val[i] == ')') {
                    // Should not happen here if we split? 
                    // But if token is "{}" (unlikely) or "})"
                }
            }
        } 
        if (strstr(token.value, "}") || strstr(token.value, ")")) {
             char *val = token.value;
             for (int i = 0; val[i] != '\0'; i++) {
                 if (val[i] == '}' || val[i] == ')') {
                    if (val[i] == '}') {
                        if (isEmpty(&stack) || strcmp(stack.items[stack.top].value, "{") != 0) {
                            printf("Error: Unmatched '}' at line %d\n", token.line);
                            errors++;
                        } else {
                            StackItem item = pop(&stack);
                            free(item.value);
                            free(item.type);
                        }
                    } else if (val[i] == ')') {
                        if (isEmpty(&stack) || strcmp(stack.items[stack.top].value, "(") != 0) {
                            printf("Error: Unmatched ')' at line %d\n", token.line);
                            errors++;
                        } else {
                            StackItem item = pop(&stack);
                            free(item.value);
                            free(item.type);
                        }
                    }
                 }
             }
        }
        
        // Add to line buffer
        if (tokenCount < 100) {
            currentLineTokens[tokenCount++] = token;
        } else {
            if (token.value) free(token.value); // Prevent leak if buffer full
        }
        
        token = getNextToken();
    }
    
    // Check last line
    if (tokenCount > 0) {
        int hasBrace = 0;
        int hasSemi = 0;
        for (int i = 0; i < tokenCount; i++) {
            if (strstr(currentLineTokens[i].value, "{") || strstr(currentLineTokens[i].value, "}")) hasBrace = 1;
            if (strstr(currentLineTokens[i].value, ";")) hasSemi = 1;
        }
        if (!hasBrace && !isControl(currentLineTokens, tokenCount)) {
             int isPreprocessor = 0;
             if (strncmp(currentLineTokens[0].value, "#", 1) == 0) isPreprocessor = 1;
             int isComment = 0;
             if (strncmp(currentLineTokens[0].value, "//", 2) == 0 || strncmp(currentLineTokens[0].value, "/*", 2) == 0) isComment = 1;
             
             if (!isPreprocessor && !isComment && !hasSemi) {
                 printf("Error: Missing semicolon at line %d\n", currentLine);
                 errors++;
             }
        }
        for (int i=0; i<tokenCount; i++) {
            if (currentLineTokens[i].value) free(currentLineTokens[i].value);
        }
    }
    
    if (!isEmpty(&stack)) {
        printf("Error: Unmatched delimiters remaining in stack.\n");
        while(!isEmpty(&stack)) {
            StackItem item = pop(&stack);
            printf("  Unmatched '%s' from line %d\n", item.value, item.line);
            free(item.value);
            free(item.type);
        }
        errors++;
    }
    
    if (errors == 0) {
        printf("Syntax Analysis Passed: No errors.\n");
    } else {
        printf("Syntax Analysis Failed: Found %d errors.\n", errors);
    }
    
    closeLexer();
}
