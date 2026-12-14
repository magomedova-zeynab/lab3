#include "insertion_sort.h"

StackStatus insertion_sort(Elem **stack) {
    Elem *sorted = NULL;
    long value;
    long temp_value;

    while (*stack != NULL) {
        if (pop(stack, &value) != STACK_SUCCESS) {
            freeStack(&sorted);
            freeStack(stack);
            return STACK_EMPTY_ERROR;
        }

        while (sorted != NULL && sorted->inf < value) {
            if (pop(&sorted, &temp_value) != STACK_SUCCESS) {
                freeStack(&sorted);
                freeStack(stack);
                return STACK_EMPTY_ERROR;
            }

            if (push(stack, temp_value) != STACK_SUCCESS) {
                freeStack(&sorted);
                freeStack(stack);
                return STACK_MEMORY_ERROR;
            }
        }

        if (push(&sorted, value) != STACK_SUCCESS) {
            freeStack(&sorted);
            freeStack(stack);
            return STACK_MEMORY_ERROR;
        }

        while (*stack != NULL && sorted != NULL && sorted->inf > (*stack)->inf) {
            if (pop(stack, &temp_value) != STACK_SUCCESS) {
                freeStack(&sorted);
                freeStack(stack);
                return STACK_EMPTY_ERROR;
            }

            if (push(&sorted, temp_value) != STACK_SUCCESS) {
                freeStack(&sorted);
                freeStack(stack);
                return STACK_MEMORY_ERROR;
            }
        }
    }

    while (sorted != NULL) {
        if (pop(&sorted, &value) != STACK_SUCCESS) {
            freeStack(&sorted);
            freeStack(stack);
            return STACK_EMPTY_ERROR;
        }

        if (push(stack, value) != STACK_SUCCESS) {
            freeStack(&sorted);
            freeStack(stack);
            return STACK_MEMORY_ERROR;
        }
    }

    return STACK_SUCCESS;
}