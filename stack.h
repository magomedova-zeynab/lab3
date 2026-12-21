#ifndef STACK_H
#define STACK_H

#include <stdio.h>

typedef struct Elem {
    long inf;
    struct Elem *link;
} Elem;

typedef struct {
    Elem *top;
} Stack;

void initStack(Stack *stack);
int push(Stack *stack, long value);
int pop(Stack *stack, long *value);
int stackToString(Stack *stack, char *str);
void printStack(Stack *stack);
int writeStack(FILE *fp, Stack *stack);
void freeStack(Stack *stack);
int readStack(char *filename, Stack *stack);

#endif