#include <stdio.h>
#include "stack.h"
#include "merge_sort.h"

static int splitStack(Stack *stack, Stack *First, Stack *Second) {
    long value;
    int count = 0;

    while (stack->top != NULL) {
        pop(stack, &value);

        if (count % 2 == 0) {
            if (push(First, value) == -1) {return -1;}
        }
        else {
            if (push(Second, value) == -1) {return -1;}
        }

        count++;
    }

    return 0;
}

static int mergeStacks(Stack *First, Stack *Second, Stack *Result) {
    Stack Temp;
    long firstValue;
    long secondValue;

    Temp.top = NULL;

    while (First->top != NULL && Second->top != NULL) {
        pop(First, &firstValue);
        pop(Second, &secondValue);

        if (firstValue > secondValue) {
            if (push(&Temp, firstValue) == -1) {return -1;}
            if (push(Second, secondValue) == -1) {return -1;}
        }
        else {
            if (push(&Temp, secondValue) == -1) {return -1;}
            if (push(First, firstValue) == -1) {return -1;}
        }
    }

    while (First->top != NULL) {
        pop(First, &firstValue);
        if (push(&Temp, firstValue) == -1) {return -1;}
    }

    while (Second->top != NULL) {
        pop(Second, &secondValue);
        if (push(&Temp, secondValue) == -1) {return -1;}
    }

    while (Temp.top != NULL) {
        pop(&Temp, &firstValue);
        if (push(Result, firstValue) == -1) {return -1;}
    }

    return 0;
}

int mergeSort(Stack *stack) {
    Stack First;
    Stack Second;

    First.top = NULL;
    Second.top = NULL;

    if (stack->top->link == NULL) {return 0;}

    if (splitStack(stack, &First, &Second) == -1) {return -1;}

    if (mergeSort(&First) == -1) {return -1;}

    if (mergeSort(&Second) == -1) {return -1;}

    if (mergeStacks(&First, &Second, stack) == -1) {return -1;}

    return 0;
}