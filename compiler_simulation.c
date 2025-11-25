#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lexer.h"
#include "parser.h"
#include "semantic.h"
#include "stack.h"

// Helper to run Lexical Analysis Simulation
void runLexerSimulation(const char *filename) {
    printf("Starting Lexical Analysis Simulation for %s...\n", filename);
    initLexer(filename);
    
    Stack stack;
    initStack(&stack);
    
    Token token = getNextToken();
    int count = 0;
    
    printf("Processing tokens...\n");
    while (token.value != NULL) {
        count++;
        printf("Line %d: Type=%s, Value='%s'\n", token.line, token.type, token.value);
        
        // Push to stack
        push(&stack, token.value, token.type, token.line);
        
        if (token.value) free(token.value);
        token = getNextToken();
    }
    
    printf("Lexical Analysis Completed. Total tokens: %d\n", count);
    
    printf("\nFinal Stack State:\n");
    display(&stack);
    
    // Clean up stack memory
    while (!isEmpty(&stack)) {
        StackItem item = pop(&stack);
        free(item.value);
        free(item.type);
    }
    
    closeLexer();
}

int main() {
    char filename[100] = "test_input.c"; // Default
    int actionChoice;
    
    while (1) {
        printf("\n========================================\n");
        printf("      Mini C Compiler Simulation\n");
        printf("========================================\n");
        printf("Current File: %s\n", filename);
        printf("----------------------------------------\n");
        printf("1. Select Input File\n");
        printf("2. Lexical Analysis\n");
        printf("3. Syntax Analysis\n");
        printf("4. Semantic Analysis\n");
        printf("5. Exit\n");
        printf("========================================\n");
        printf("Enter choice: ");
        
        if (scanf("%d", &actionChoice) != 1) {
            while (getchar() != '\n'); continue;
        }
        
        if (actionChoice == 1) {
            printf("Enter filename: ");
            scanf("%s", filename);
        }
        else if (actionChoice == 2) {
            runLexerSimulation(filename);
        }
        else if (actionChoice == 3) {
            checkSyntax(filename);
        }
        else if (actionChoice == 4) {
            performSemanticAnalysis(filename);
        }
        else if (actionChoice == 5) {
            printf("Exiting...\n");
            return 0;
        }
        else {
            printf("Invalid choice.\n");
        }
    }
    return 0;
}
