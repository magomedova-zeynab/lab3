#include "insertion_sort.h"

int insertionSort(Stack *stack) {
    Stack temp;
    long value;
    long temp_value;

    temp.top = NULL;
    while (stack->top->link != NULL) {
        pop(stack, &value);
        if (push(&temp, value) == -1) {return -1;}
    }

    while (temp.top != NULL) {
        pop(&temp, &temp_value);

        while (stack->top != NULL) {
            pop(stack, &value);

            if (temp_value > value) {
                if (push(stack, value) == -1)  {return -1;}
                break;
            }

            if (push(&temp, value) == -1)  {return -1;}
        }

        if (push(stack, temp_value) == -1)  {return -1;}

        while (temp.top != NULL) {
            pop(stack, &value);
            pop(&temp, &temp_value);

            if (value <= temp_value) {
                if (push(stack, value) == -1)  {return -1;}
                if (push(stack, temp_value) == -1)  {return -1;}
            }
            else {
                if (push(stack, value) == -1)  {return -1;}
                if (push(&temp, temp_value) == -1)  {return -1;}

                break;
            }
        }
    }

    

    return 0;
}