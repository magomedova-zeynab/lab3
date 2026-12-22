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

int push(Stack *stack, long value);
int pop(Stack *stack, long *value);
void freeStack(Stack *stack);

#endif