#ifndef STACK_H
#define STACK_H
#include <stdio.h>

typedef struct Elem {
    long inf;
    struct Elem *link;
} Elem;

typedef enum {
    STACK_SUCCESS,
    STACK_MEMORY_ERROR,
    STACK_EMPTY_ERROR
} StackStatus;

StackStatus push(Elem **Top, long value);
StackStatus pop(Elem **Top, long *value);
void freeStack(Elem **Top);
void writeStack(FILE *fp, Elem **stack);
void printStack(Elem **stack);

#endif