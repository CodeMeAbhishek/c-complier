#ifndef STACK_H
#define STACK_H

#define MAX_SIZE 1000

typedef struct {
    char *value;
    char *type;
    int line;
} StackItem;

typedef struct {
    StackItem items[MAX_SIZE];
    int top;
} Stack;

void initStack(Stack *s);
int isFull(Stack *s);
int isEmpty(Stack *s);
void push(Stack *s, char *value, const char *type, int line);
StackItem pop(Stack *s);
void display(Stack *s);

#endif
