#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "stack.h"

int push(Stack *stack, long value) {
    Elem *p = (Elem*)malloc(sizeof(Elem));

    if (p == NULL) {return -1;}

    p->inf = value;
    p->link = stack->top;
    stack->top = p;

    return 0;
}

int pop(Stack *stack, long *value) {
    Elem *p = stack->top;

    *value = p->inf;
    stack->top = p->link;
    free(p);

    return 0;
}

void freeStack(Stack *stack) {
    long value;

    while (stack->top != NULL) {
        pop(stack, &value);
    }
}