#ifndef STACK_H
#define STACK_H

typedef struct Elem
{
    int inf;
    struct Elem *link;
} Elem;

typedef enum
{
    STACK_SUCCESS,
    STACK_MEMORY_ERROR,
    STACK_EMPTY_ERROR
} StackStatus;

StackStatus push(Elem **Top, int value);
StackStatus pop(Elem **Top, int *value);
void printStack(Elem *Top);
void freeStack(Elem **Top);

#endif