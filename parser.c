#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lexer.h"
#include "stack.h"

// Helper to check if a list of tokens represents a control statement
int isControl(Token *tokens, int count) {
    if (count == 0) return 0;
    if (strcmp(tokens[0].value, "if") == 0 || 
        strcmp(tokens[0].value, "for") == 0 || 
        strcmp(tokens[0].value, "while") == 0 || 
        strcmp(tokens[0].value, "else") == 0 ||
        strcmp(tokens[0].value, "case") == 0 ||
        strncmp(tokens[0].value, "default", 7) == 0) {
        return 1;
    }
    return 0;
}

// Helper to check if a list of tokens looks like a function definition
int isFunction(Token *tokens, int count) {
    int hasParenOpen = 0;
    int hasParenClose = 0;
    int hasType = 0;
    
    for (int i = 0; i < count; i++) {
        if (strstr(tokens[i].value, "(")) hasParenOpen = 1;
        if (strstr(tokens[i].value, ")")) hasParenClose = 1;
        if (strcmp(tokens[i].value, "int") == 0 || 
            strcmp(tokens[i].value, "void") == 0 || 
            strcmp(tokens[i].value, "char") == 0 || 
            strcmp(tokens[i].value, "float") == 0 || 
            strcmp(tokens[i].value, "double") == 0) {
            hasType = 1;
        }
    }
    
    return (hasParenOpen && hasParenClose && hasType);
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
        // printf("Debug: Token '%s' Line %d\n", token.value, token.line);
        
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
                
                if (!hasBrace && !isControl(currentLineTokens, tokenCount) && !isFunction(currentLineTokens, tokenCount)) {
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
                free(currentLineTokens[i].value);
            }
            tokenCount = 0;
            // printf("Debug: Updating currentLine from %d to %d\n", currentLine, token.line);
            currentLine = token.line;
        }
        
        // Process current token for Delimiter Stack
        // Check if token contains delimiters, as they might be attached
        if (strstr(token.value, "{") || strstr(token.value, "(") || 
            strstr(token.value, "}") || strstr(token.value, ")")) {
            char *val = token.value;
            for (int i = 0; val[i] != '\0'; i++) {
                if (val[i] == '{' || val[i] == '(') {
                    char str[2] = {val[i], '\0'};
                    push(&stack, str, "DELIMITER", token.line);
                } else if (val[i] == '}' || val[i] == ')') {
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
        
        if (!hasBrace && !isControl(currentLineTokens, tokenCount) && !isFunction(currentLineTokens, tokenCount)) {
             int isPreprocessor = 0;
             if (strncmp(currentLineTokens[0].value, "#", 1) == 0) isPreprocessor = 1;
             int isComment = 0;
             if (strncmp(currentLineTokens[0].value, "//", 2) == 0 || 
                 strncmp(currentLineTokens[0].value, "/*", 2) == 0 ||
                 strncmp(currentLineTokens[0].value, "*", 1) == 0) isComment = 1;

             if (!isPreprocessor && !isComment && !hasSemi) {
                 printf("Error: Missing semicolon at line %d\n", currentLine);
                 errors++;
             }
        }
        for (int i=0; i<tokenCount; i++) free(currentLineTokens[i].value);
    }
    
    // Check remaining items in stack
    while (!isEmpty(&stack)) {
        StackItem item = pop(&stack);
        printf("Error: Unmatched '%s' at line %d\n", item.value, item.line);
        errors++;
        free(item.value);
        free(item.type);
    }
    
    if (errors == 0) {
        printf("No syntax errors found!\n");
    } else {
        printf("Found %d syntax errors.\n", errors);
    }
    
    closeLexer();
}

int main() {
    const char *filename = "test_input.c";
    checkSyntax(filename);
    return 0;
}
