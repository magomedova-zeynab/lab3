#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

StackStatus push(Elem **Top, int value) {
    Elem *p;

    p = (Elem*)malloc(sizeof(Elem));

    if (p == NULL) {return STACK_MEMORY_ERROR;}

    p->inf = value;
    p->link = *Top;
    *Top = p;

    return STACK_SUCCESS;
}
StackStatus pop(Elem **Top, int *value) {
    Elem *p;

    if (*Top == NULL)
    {
        return STACK_EMPTY_ERROR;
    }

    p = *Top;
    *value = p->inf;
    *Top = p->link;
    free(p);

    return STACK_SUCCESS;
}
void printStack(Elem *Top) {
    Elem *p = Top;

    if (Top == NULL)
    {
        printf("Стек пуст\n");
        return;
    }

    while (p != NULL) {
        printf("%d\n", p->inf);
        p = p->link;
    }
}
void freeStack(Elem **Top){
    Elem *p;

    while (*Top != NULL)
    {
        p = *Top;
        *Top = p->link;
        free(p);
    }
}