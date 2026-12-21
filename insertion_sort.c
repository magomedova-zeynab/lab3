#include "insertion_sort.h"

static int clearSt(Stack *First, Stack *Second) {
    freeStack(First);
    freeStack(Second);
    return -1;
}

int insertionSort(Stack *stack) {
    Stack temp;
    long value;
    long temp_value;

    initStack(&temp);
    while (stack->top->link != NULL) {
        pop(stack, &value);
        if (push(&temp, value) == -1) {return clearSt(stack, &temp);}
    }

    while (temp.top != NULL) {
        pop(&temp, &temp_value);

        while (stack->top != NULL) {
            pop(stack, &value);

            if (temp_value > value) {
                if (push(stack, value) == -1)  {return clearSt(stack, &temp);}
                break;
            }

            if (push(&temp, value) == -1)  {return clearSt(stack, &temp);}
        }

        if (push(stack, temp_value) == -1)  {return clearSt(stack, &temp);}

        while (temp.top != NULL) {
            pop(stack, &value);
            pop(&temp, &temp_value);

            if (value <= temp_value) {
                if (push(stack, value) == -1)  {return clearSt(stack, &temp);}
                if (push(stack, temp_value) == -1)  {return clearSt(stack, &temp);}
            }
            else {
                if (push(stack, value) == -1)  {return clearSt(stack, &temp);}
                if (push(&temp, temp_value) == -1)  {return clearSt(stack, &temp);}

                break;
            }
        }
    }

    

    return 0;
}