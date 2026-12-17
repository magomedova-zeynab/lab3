#include "insertion_sort.h"

int insertionSort(Stack *stack) {
    Stack sorted;
    long value;
    long temp_value;

    initStack(&sorted);

    while (stack->top != NULL) {
        pop(stack, &value);

        while (sorted.top != NULL) {
            pop(&sorted, &temp_value);

            if (temp_value > value) {
                if (push(&sorted, temp_value) == -1) {
                    freeStack(&sorted);
                    freeStack(stack);
                    return -1;
                }
                break;
            }

            if (push(stack, temp_value) == -1) {
                freeStack(&sorted);
                freeStack(stack);
                return -1;
            }
        }

        if (push(&sorted, value) == -1) {
            freeStack(&sorted);
            freeStack(stack);
            return -1;
        }

        while (stack->top != NULL) {
            pop(stack, &value);
            pop(&sorted, &temp_value);

            if (value <= temp_value) {
                if (push(&sorted, temp_value) == -1) {
                    freeStack(&sorted);
                    freeStack(stack);
                    return -1;
                }

                if (push(&sorted, value) == -1) {
                    freeStack(&sorted);
                    freeStack(stack);
                    return -1;
                }
            }
            else {
                if (push(&sorted, temp_value) == -1) {
                    freeStack(&sorted);
                    freeStack(stack);
                    return -1;
                }

                if (push(stack, value) == -1) {
                    freeStack(&sorted);
                    freeStack(stack);
                    return -1;
                }

                break;
            }
        }
    }

    while (sorted.top != NULL) {
        pop(&sorted, &value);

        if (push(stack, value) == -1) {
            freeStack(&sorted);
            freeStack(stack);
            return -1;
        }
    }

    return 0;
}