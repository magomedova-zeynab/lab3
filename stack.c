#include <stdlib.h>
#include "stack.h"

StackStatus push(Elem **Top, long value) {
    Elem *p;

    p = (Elem*)malloc(sizeof(Elem));

    if (p == NULL) {return STACK_MEMORY_ERROR;}

    p->inf = value;
    p->link = *Top;
    *Top = p;

    return STACK_SUCCESS;
}
StackStatus pop(Elem **Top, long *value) {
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
void writeStack(FILE *fp, Elem **stack) {
    Elem *temp = NULL;
    long value;

    while (*stack != NULL) {
        pop(stack, &value);
        push(&temp, value);
    }

    while (temp != NULL) {
        pop(&temp, &value);
        fprintf(fp, "%ld ", value);
        push(stack, value);
    }

    fprintf(fp, "\n");
}
void printStack(Elem **stack) {
    Elem *temp = NULL;
    long value;

    while (*stack != NULL) {
        pop(stack, &value);
        push(&temp, value);
    }

    while (temp != NULL) {
        pop(&temp, &value);
        printf("%ld ", value);
        push(stack, value);
    }

    printf("\n");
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