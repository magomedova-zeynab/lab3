#ifndef MERGE_SORT_H
#define MERGE_SORT_H

#include "stack.h"

void splitStack(Elem **Top, Elem **First, Elem **Second);
void mergeStacks(Elem **First, Elem **Second, Elem **Result);
void mergeSort(Elem **Top);

#endif