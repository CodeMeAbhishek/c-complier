#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "stack.h"

void initStack(Stack *s) {
    s->top = -1;
}

int isFull(Stack *s) {
    return s->top == MAX_SIZE - 1;
}

int isEmpty(Stack *s) {
    return s->top == -1;
}

void push(Stack *s, char *value, const char *type, int line) {
    if (isFull(s)) {
        printf("Stack Overflow! Cannot push %s\n", value);
    } else {
        s->top++;
        // Allocate memory for the string copy to ensure it persists
        // Using malloc and strcpy instead of strdup
        s->items[s->top].value = (char *)malloc(strlen(value) + 1);
        s->items[s->top].type = (char *)malloc(strlen(type) + 1);
        s->items[s->top].line = line;
        
        if (s->items[s->top].value == NULL || s->items[s->top].type == NULL) {
             printf("Memory allocation failed for %s\n", value);
             s->top--;
        } else {
            strcpy(s->items[s->top].value, value);
            strcpy(s->items[s->top].type, type);
        }
    }
}

StackItem pop(Stack *s) {
    StackItem emptyItem = {NULL, NULL};
    if (isEmpty(s)) {
        printf("Stack Underflow!\n");
        return emptyItem;
    } else {
        StackItem item = s->items[s->top];
        s->top--;
        return item;
    }
}

void display(Stack *s) {
    if (isEmpty(s)) {
        printf("Stack is empty.\n");
    } else {
        printf("Current Stack Content (Top to Bottom):\n");
        printf("| %-15s | %-20s | %-4s |\n", "TYPE", "VALUE", "LINE");
        printf("|-----------------|----------------------|------|\n");
        for (int i = s->top; i >= 0; i--) {
            printf("| %-15s | %-20s | %-4d |\n", s->items[i].type, s->items[i].value, s->items[i].line);
        }
        printf("------\n");
    }
}
