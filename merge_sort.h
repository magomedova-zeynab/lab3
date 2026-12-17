#ifndef MERGE_SORT_H
#define MERGE_SORT_H

#include "stack.h"

int clearStacks(Stack *First, Stack *Second, Stack *Temp, Stack *Result);
int splitStack(Stack *stack, Stack *First, Stack *Second);
int mergeStacks(Stack *First, Stack *Second, Stack *Result);
int mergeSort(Stack *stack);

#endif