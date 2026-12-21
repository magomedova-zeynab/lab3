#include <stdio.h>
#include "stack.h"
#include "merge_sort.h"

static int clearStacks(Stack *First, Stack *Second, Stack *Temp, Stack *Result) {
    freeStack(First);
    freeStack(Second);
    freeStack(Temp);
    freeStack(Result);
    return -1;
}

static int splitStack(Stack *stack, Stack *First, Stack *Second) {
    long value;
    int count = 0;

    while (stack->top != NULL) {
        pop(stack, &value);

        if (count % 2 == 0) {
            if (push(First, value) == -1) {
                freeStack(stack);
                freeStack(First);
                freeStack(Second);
                return -1;
            }
        }
        else {
            if (push(Second, value) == -1) {
                freeStack(stack);
                freeStack(First);
                freeStack(Second);
                return -1;
            }
        }

        count++;
    }

    return 0;
}

static int mergeStacks(Stack *First, Stack *Second, Stack *Result) {
    Stack Temp;
    long firstValue;
    long secondValue;

    initStack(&Temp);

    while (First->top != NULL && Second->top != NULL) {
        pop(First, &firstValue);
        pop(Second, &secondValue);

        if (firstValue > secondValue) {
            if (push(&Temp, firstValue) == -1) {return clearStacks(First, Second, &Temp, Result);}
            if (push(Second, secondValue) == -1) {return clearStacks(First, Second, &Temp, Result);}
        }
        else {
            if (push(&Temp, secondValue) == -1) {return clearStacks(First, Second, &Temp, Result);}
            if (push(First, firstValue) == -1) {return clearStacks(First, Second, &Temp, Result);}
        }
    }

    while (First->top != NULL) {
        pop(First, &firstValue);
        if (push(&Temp, firstValue) == -1) {return clearStacks(First, Second, &Temp, Result);}
    }

    while (Second->top != NULL) {
        pop(Second, &secondValue);
        if (push(&Temp, secondValue) == -1) {return clearStacks(First, Second, &Temp, Result);}
    }

    while (Temp.top != NULL) {
        pop(&Temp, &firstValue);
        if (push(Result, firstValue) == -1) {return clearStacks(First, Second, &Temp, Result);}
    }

    return 0;
}

int mergeSort(Stack *stack) {
    Stack First;
    Stack Second;

    initStack(&First);
    initStack(&Second);

    if (stack->top->link == NULL) {return 0;}

    if (splitStack(stack, &First, &Second) == -1) {return -1;}

    if (mergeSort(&First) == -1) {
        freeStack(&Second);
        freeStack(stack);
        return -1;
    }

    if (mergeSort(&Second) == -1) {
        freeStack(&First);
        freeStack(stack);
        return -1;
    }

    if (mergeStacks(&First, &Second, stack) == -1) {return -1;}

    return 0;
}