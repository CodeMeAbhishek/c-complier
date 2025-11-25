/*
================================================================================
    SIMPLE C COMPILER - EDUCATIONAL VERSION
    For B.Tech CSE 2nd Year Students

    Demonstrates: ARRAYS, STACK, LINKED LIST

    Three Phases:
    1. LEXICAL ANALYSIS  - Break code into tokens (uses ARRAY & STACK)
    2. SYNTAX ANALYSIS   - Check grammar rules (uses STACK & LINKED LIST)
    3. SEMANTIC ANALYSIS - Check meaning (uses LINKED LIST)
================================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// ============================================================================
//                          DATA STRUCTURES
// ============================================================================

// 1. TOKEN STRUCTURE - To store each word/symbol from code
typedef struct {
    int type;           // What kind of token? (keyword, number, etc.)
    char text[50];      // The actual text
    int lineNo;         // Which line in code
} Token;

// 2. SYMBOL TABLE NODE (LINKED LIST) - To store variable information
typedef struct Symbol {
    char name[50];          // Variable name
    char dataType[20];      // Data type (int, float, etc.)
    int declareLine;        // Where it was declared
    int isUsed;             // Did we use this variable?
    struct Symbol *next;    // Pointer to next symbol (LINKED LIST!)
} Symbol;

// ============================================================================
//                          GLOBAL VARIABLES
// ============================================================================

// DATA STRUCTURE 1: ARRAY - To store all tokens
Token tokens[500];
int tokenCount = 0;

// DATA STRUCTURE 2: STACK - To match brackets (using array)
char bracketStack[100];
int stackTop = -1;

// DATA STRUCTURE 3: LINKED LIST - Symbol table (list of variables)
Symbol *symbolTableHead = NULL;

// Token type constants
#define TYPE_KEYWORD    1
#define TYPE_IDENTIFIER 2
#define TYPE_NUMBER     3
#define TYPE_OPERATOR   4
#define TYPE_BRACKET    5
#define TYPE_SEMICOLON  6

// ============================================================================
//                    STACK OPERATIONS (Array-based)
// ============================================================================

// PUSH operation - Add element to top of stack
void push(char c) {
    if (stackTop < 99) {
        stackTop = stackTop + 1;
        bracketStack[stackTop] = c;
        printf("   [STACK] Pushed '%c' | Stack size: %d\n", c, stackTop + 1);
    }
}

// POP operation - Remove element from top of stack
char pop() {
    if (stackTop >= 0) {
        char c = bracketStack[stackTop];
        stackTop = stackTop - 1;
        printf("   [STACK] Popped '%c' | Stack size: %d\n", c, stackTop + 1);
        return c;
    }
    return '\0';
}

// Check if stack is empty
int isStackEmpty() {
    return (stackTop == -1);
}

// ============================================================================
//              LINKED LIST OPERATIONS (Symbol Table)
// ============================================================================

// INSERT operation - Add new variable to symbol table
void addSymbol(char name[], char type[], int line) {
    // Create new node
    Symbol *newNode = (Symbol *)malloc(sizeof(Symbol));
    strcpy(newNode->name, name);
    strcpy(newNode->dataType, type);
    newNode->declareLine = line;
    newNode->isUsed = 0;

    // Insert at beginning (head insertion)
    newNode->next = symbolTableHead;
    symbolTableHead = newNode;

    printf("   [LINKED LIST] Added symbol '%s' of type '%s' at line %d\n",
           name, type, line);
}

// SEARCH operation - Find variable in symbol table
Symbol* findSymbol(char name[]) {
    Symbol *current = symbolTableHead;

    // Traverse the linked list
    while (current != NULL) {
        if (strcmp(current->name, name) == 0) {
            return current;  // Found!
        }
        current = current->next;  // Move to next node
    }
    return NULL;  // Not found
}

// DISPLAY operation - Print all symbols
void displaySymbolTable() {
    printf("\n   Symbol Table (Linked List Traversal):\n");
    printf("   %-15s %-10s %-8s %-10s\n", "Variable", "Type", "Line", "Used?");
    printf("   -------------------------------------------------\n");

    Symbol *current = symbolTableHead;
    while (current != NULL) {
        printf("   %-15s %-10s %-8d %-10s\n",
               current->name,
               current->dataType,
               current->declareLine,
               current->isUsed ? "YES" : "NO");
        current = current->next;  // Move to next node
    }
}

// FREE operation - Delete all nodes
void freeSymbolTable() {
    Symbol *current = symbolTableHead;
    while (current != NULL) {
        Symbol *temp = current;
        current = current->next;
        free(temp);
    }
    symbolTableHead = NULL;
}

// ============================================================================
//                     HELPER FUNCTIONS
// ============================================================================

// Check if a word is a C keyword
int isKeyword(char word[]) {
    char *keywords[] = {"int", "float", "char", "if", "else", "for",
                        "while", "return", "main"};
    int count = 9;

    for (int i = 0; i < count; i++) {
        if (strcmp(word, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

// Check if character is an operator
int isOperator(char c) {
    return (c == '+' || c == '-' || c == '*' || c == '/' ||
            c == '=' || c == '<' || c == '>' || c == '%');
}

// Check if identifier is actually a number (all digits)
int isNumberString(char str[]) {
    if (str[0] == '\0') return 0;
    for (int i = 0; str[i] != '\0'; i++) {
        if (!isdigit(str[i])) {
            return 0;
        }
    }
    return 1;
}

// Check if identifier is a string literal (starts with quote)
int isStringLiteral(char str[]) {
    return (str[0] == '"' || str[0] == '\'');
}

// Check if identifier is a library function
int isLibraryFunction(char str[]) {
    char *libFuncs[] = {"printf", "scanf", "malloc", "free", "strlen", 
                        "strcpy", "strcmp", "fopen", "fclose", "fread"};
    int count = 10;
    for (int i = 0; i < count; i++) {
        if (strcmp(str, libFuncs[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

// Add a token to the token array
void addToken(int type, char text[], int line) {
    tokens[tokenCount].type = type;
    strcpy(tokens[tokenCount].text, text);
    tokens[tokenCount].lineNo = line;
    tokenCount++;
}

// ============================================================================
//              PHASE 1: LEXICAL ANALYSIS (TOKENIZATION)
//              Uses: ARRAY (to store tokens) + STACK (bracket matching)
// ============================================================================

void lexicalAnalysis(char *code) {
    printf("\n");
    printf("========================================\n");
    printf("  PHASE 1: LEXICAL ANALYSIS\n");
    printf("  (Breaking code into tokens)\n");
    printf("========================================\n\n");

    printf("Source Code:\n%s\n\n", code);

    int lineNo = 1;
    int i = 0;
    char buffer[50];  // Temporary buffer to build words
    int bufLen = 0;

    printf("Processing character by character:\n\n");

    while (code[i] != '\0') {
        char ch = code[i];

        // Skip preprocessor directives (lines starting with #)
        if (ch == '#') {
            // Skip until end of line
            while (code[i] != '\0' && code[i] != '\n') {
                i++;
            }
            // If we hit a newline, increment line number and continue
            if (code[i] == '\n') {
                lineNo++;
                i++;
            }
            continue;
        }

        // Handle string literals (skip entire string)
        if (ch == '"' || ch == '\'') {
            char quoteChar = ch;
            i++; // Skip opening quote
            
            // Skip until closing quote (handle escaped quotes)
            while (code[i] != '\0') {
                if (code[i] == '\\' && code[i+1] != '\0') {
                    i += 2; // Skip escaped character
                    continue;
                }
                if (code[i] == quoteChar) {
                    i++; // Skip closing quote
                    break;
                }
                if (code[i] == '\n') {
                    lineNo++; // Count newlines inside string
                }
                i++;
            }
            continue; // Skip the entire string literal
        }

        // Skip whitespace
        if (ch == ' ' || ch == '\t' || ch == '\n') {
            // If we have something in buffer, process it
            if (bufLen > 0) {
                buffer[bufLen] = '\0';

                // Check what type of token it is
                if (isKeyword(buffer)) {
                    printf("Found KEYWORD: '%s'\n", buffer);
                    addToken(TYPE_KEYWORD, buffer, lineNo);
                } else if (isdigit(buffer[0])) {
                    printf("Found NUMBER: '%s'\n", buffer);
                    addToken(TYPE_NUMBER, buffer, lineNo);
                } else {
                    printf("Found IDENTIFIER: '%s'\n", buffer);
                    addToken(TYPE_IDENTIFIER, buffer, lineNo);
                }

                bufLen = 0;  // Clear buffer
            }
            // Increment line number for newlines
            if (ch == '\n') {
                lineNo++;
            }
            i++;
            continue;
        }

        // Handle opening brackets - PUSH to STACK
        if (ch == '(' || ch == '{') {
            if (bufLen > 0) {
                buffer[bufLen] = '\0';
                if (isKeyword(buffer)) {
                    addToken(TYPE_KEYWORD, buffer, lineNo);
                } else {
                    addToken(TYPE_IDENTIFIER, buffer, lineNo);
                }
                bufLen = 0;
            }

            char temp[2] = {ch, '\0'};
            printf("Found BRACKET: '%c'\n", ch);
            addToken(TYPE_BRACKET, temp, lineNo);
            push(ch);  // STACK OPERATION!
            i++;
            continue;
        }

        // Handle closing brackets - POP from STACK and match
        if (ch == ')' || ch == '}') {
            if (bufLen > 0) {
                buffer[bufLen] = '\0';
                if (isKeyword(buffer)) {
                    addToken(TYPE_KEYWORD, buffer, lineNo);
                } else {
                    addToken(TYPE_IDENTIFIER, buffer, lineNo);
                }
                bufLen = 0;
            }

            char temp[2] = {ch, '\0'};
            printf("Found BRACKET: '%c'\n", ch);
            addToken(TYPE_BRACKET, temp, lineNo);

            char popped = pop();  // STACK OPERATION!
            // Check if brackets match
            if ((popped == '(' && ch == ')') || (popped == '{' && ch == '}')) {
                printf("   [OK] Brackets matched!\n");
            } else {
                printf("   [ERROR] Bracket mismatch!\n");
            }
            i++;
            continue;
        }

        // Handle semicolon
        if (ch == ';') {
            if (bufLen > 0) {
                buffer[bufLen] = '\0';
                if (isdigit(buffer[0])) {
                    addToken(TYPE_NUMBER, buffer, lineNo);
                } else {
                    addToken(TYPE_IDENTIFIER, buffer, lineNo);
                }
                bufLen = 0;
            }
            printf("Found SEMICOLON: ';'\n");
            addToken(TYPE_SEMICOLON, ";", lineNo);
            i++;
            continue;
        }

        // Handle operators
        if (isOperator(ch)) {
            if (bufLen > 0) {
                buffer[bufLen] = '\0';
                if (isdigit(buffer[0])) {
                    addToken(TYPE_NUMBER, buffer, lineNo);
                } else {
                    addToken(TYPE_IDENTIFIER, buffer, lineNo);
                }
                bufLen = 0;
            }
            char temp[2] = {ch, '\0'};
            printf("Found OPERATOR: '%c'\n", ch);
            addToken(TYPE_OPERATOR, temp, lineNo);
            i++;
            continue;
        }

        // Build word/number in buffer
        buffer[bufLen] = ch;
        bufLen++;
        i++;
    }

    printf("\n[OK] Lexical Analysis Complete!\n");
    printf("Total tokens generated: %d\n", tokenCount);
    printf("Brackets properly matched: %s\n",
           isStackEmpty() ? "YES" : "NO");
}

// ============================================================================
//              PHASE 2: SYNTAX ANALYSIS (PARSING)
//              Uses: STACK (structure validation) + LINKED LIST (symbol table)
// ============================================================================

void syntaxAnalysis() {
    printf("\n");
    printf("========================================\n");
    printf("  PHASE 2: SYNTAX ANALYSIS\n");
    printf("  (Checking grammar & building symbols)\n");
    printf("========================================\n\n");

    printf("Analyzing token stream:\n\n");

    // Display all tokens (ARRAY traversal)
    printf("Token Stream (Array):\n");
    printf("%-5s %-12s %-15s\n", "No.", "Type", "Value");
    printf("------------------------------------\n");
    for (int i = 0; i < tokenCount; i++) {
        char *typeName;
        switch(tokens[i].type) {
            case TYPE_KEYWORD: typeName = "KEYWORD"; break;
            case TYPE_IDENTIFIER: typeName = "IDENTIFIER"; break;
            case TYPE_NUMBER: typeName = "NUMBER"; break;
            case TYPE_OPERATOR: typeName = "OPERATOR"; break;
            case TYPE_BRACKET: typeName = "BRACKET"; break;
            case TYPE_SEMICOLON: typeName = "SEMICOLON"; break;
            default: typeName = "UNKNOWN";
        }
        printf("%-5d %-12s %-15s\n", i+1, typeName, tokens[i].text);
    }

    printf("\n\nParsing for variable declarations:\n");
    printf("Looking for pattern: TYPE IDENTIFIER = NUMBER ;\n\n");

    // Parse through tokens looking for declarations
    int i = 0;
    while (i < tokenCount) {
        // Check for declaration pattern: type identifier = number ;
        if (tokens[i].type == TYPE_KEYWORD &&
            (strcmp(tokens[i].text, "int") == 0 ||
             strcmp(tokens[i].text, "float") == 0 ||
             strcmp(tokens[i].text, "char") == 0)) {

            // Found a type keyword
            if (i + 1 < tokenCount && tokens[i+1].type == TYPE_IDENTIFIER) {
                // Found identifier after type
                printf("Declaration found:\n");
                printf("   Type: %s\n", tokens[i].text);
                printf("   Variable: %s\n", tokens[i+1].text);
                printf("   Line: %d\n", tokens[i].lineNo);

                // Add to symbol table (LINKED LIST OPERATION!)
                addSymbol(tokens[i+1].text, tokens[i].text, tokens[i].lineNo);

                // Check if there's initialization
                if (i + 2 < tokenCount &&
                    tokens[i+2].type == TYPE_OPERATOR &&
                    strcmp(tokens[i+2].text, "=") == 0) {
                    printf("   Initialized with: %s\n", tokens[i+3].text);
                }
                printf("\n");
            }
        }
        i++;
    }

    printf("[OK] Syntax Analysis Complete!\n");
}

// ============================================================================
//         PHASE 3: SEMANTIC ANALYSIS (MEANING CHECK)
//         Uses: LINKED LIST (check symbol table)
// ============================================================================

void semanticAnalysis() {
    printf("\n");
    printf("========================================\n");
    printf("  PHASE 3: SEMANTIC ANALYSIS\n");
    printf("  (Checking if code makes sense)\n");
    printf("========================================\n\n");

    printf("Checking variable usage:\n\n");

    int errors = 0;

    // Go through all tokens
    for (int i = 0; i < tokenCount; i++) {
        if (tokens[i].type == TYPE_IDENTIFIER) {
            // Skip if it's actually a number (misclassified)
            if (isNumberString(tokens[i].text)) {
                continue;
            }
            
            // Skip if it's a string literal
            if (isStringLiteral(tokens[i].text)) {
                continue;
            }
            
            // Skip if it's a library function
            if (isLibraryFunction(tokens[i].text)) {
                continue;
            }
            
            // Check if it's a declaration or usage
            int isDeclaration = 0;

            // If previous token is a type keyword, it's a declaration
            if (i > 0 && tokens[i-1].type == TYPE_KEYWORD) {
                isDeclaration = 1;
            }

            if (!isDeclaration) {
                // It's a usage - check if declared
                printf("Variable '%s' used at line %d\n",
                       tokens[i].text, tokens[i].lineNo);

                Symbol *sym = findSymbol(tokens[i].text);

                if (sym == NULL) {
                    printf("   [ERROR] Variable not declared!\n");
                    errors++;
                } else {
                    printf("   [OK] Variable found in symbol table\n");
                    printf("   [OK] Declared at line %d as '%s'\n",
                           sym->declareLine, sym->dataType);
                    sym->isUsed = 1;  // Mark as used
                }
                printf("\n");
            }
        }
    }

    // Check for unused variables
    printf("Checking for unused variables:\n");
    Symbol *current = symbolTableHead;
    while (current != NULL) {
        if (current->isUsed == 0) {
            printf("   [WARNING] Variable '%s' declared but never used\n",
                   current->name);
        }
        current = current->next;
    }

    printf("\n[OK] Semantic Analysis Complete!\n");
    printf("Total errors: %d\n", errors);
}

// ============================================================================
//                          MAIN FUNCTION
// ============================================================================

int main(int argc, char *argv[]) {
    printf("\n");
    printf("*********************************************************\n");
    printf("*                                                       *\n");
    printf("*       SIMPLE C COMPILER - EDUCATIONAL VERSION        *\n");
    printf("*       For B.Tech CSE 2nd Year Students               *\n");
    printf("*                                                       *\n");
    printf("*       Demonstrates: Arrays, Stack, Linked List       *\n");
    printf("*                                                       *\n");
    printf("*********************************************************\n");

    // Check if file path is provided
    if (argc < 2) {
        printf("\nError: Please provide a file path as argument.\n");
        printf("Usage: %s <file_path>\n", argv[0]);
        return 1;
    }

    // Read file content
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("\nError: Cannot open file '%s'\n", argv[1]);
        return 1;
    }

    // Get file size
    fseek(file, 0, SEEK_END);
    long fileSize = ftell(file);
    fseek(file, 0, SEEK_SET);

    // Allocate memory for file content
    char *code = (char *)malloc(fileSize + 1);
    if (code == NULL) {
        printf("\nError: Memory allocation failed\n");
        fclose(file);
        return 1;
    }

    // Read file content
    size_t bytesRead = fread(code, 1, fileSize, file);
    code[bytesRead] = '\0';
    fclose(file);

    printf("\nReading file: %s\n", argv[1]);
    printf("File size: %ld bytes\n", fileSize);

    // PHASE 1: Break code into tokens (ARRAY + STACK)
    lexicalAnalysis(code);

    // PHASE 2: Check grammar and build symbol table (STACK + LINKED LIST)
    syntaxAnalysis();

    // PHASE 3: Check meaning (LINKED LIST)
    semanticAnalysis();

    // Display final symbol table
    printf("\n");
    printf("========================================\n");
    printf("  FINAL RESULTS\n");
    printf("========================================\n");
    displaySymbolTable();

    // Cleanup
    printf("\n\nCleaning up memory...\n");
    freeSymbolTable();
    free(code);
    printf("[OK] Memory freed successfully!\n");

    printf("\n*********************************************************\n");
    printf("*                   COMPILATION COMPLETE                *\n");
    printf("*********************************************************\n\n");

    return 0;
}
