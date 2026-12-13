#include <stddef.h>
#include "insertion_sort.h"

void clear_sort_stacks(Elem **stack, Elem **source,Elem **sorted, Elem **temp) {
    freeStack(source);
    freeStack(sorted);
    freeStack(temp);
    *stack = NULL;
}

StackStatus insertion_sort(Elem **stack) {
    Elem *source = *stack;
    Elem *sorted = NULL;
    Elem *temp = NULL;

    long value;
    long temp_value;

    while (source != NULL) {
        if (pop(&source, &value) != STACK_SUCCESS) {
            clear_sort_stacks(stack, &source, &sorted, &temp);
            return STACK_EMPTY_ERROR;
        }

        while (sorted != NULL && sorted->inf > value) {
            if (pop(&sorted, &temp_value) != STACK_SUCCESS) {
                clear_sort_stacks(stack, &source, &sorted, &temp);
                return STACK_EMPTY_ERROR;
            }

            if (push(&temp, temp_value) != STACK_SUCCESS) {
                clear_sort_stacks(stack, &source, &sorted, &temp);
                return STACK_MEMORY_ERROR;
            }
        }

        if (push(&sorted, value) != STACK_SUCCESS) {
            clear_sort_stacks(stack, &source, &sorted, &temp);
            return STACK_MEMORY_ERROR;
        }

        while (temp != NULL) {
            if (pop(&temp, &temp_value) != STACK_SUCCESS) {
                clear_sort_stacks(stack, &source, &sorted, &temp);
                return STACK_EMPTY_ERROR;
            }

            if (push(&sorted, temp_value) != STACK_SUCCESS) {
                clear_sort_stacks(stack, &source, &sorted, &temp);
                return STACK_MEMORY_ERROR;
            }
        }
    }

    *stack = sorted;

    return STACK_SUCCESS;
}