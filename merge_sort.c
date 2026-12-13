#include <stdio.h>
#include "stack.h"
#include "merge_sort.h"

void splitStack(Elem **Top, Elem **First, Elem **Second) {
    long value;
    int count = 0;

    while (*Top != NULL) {
        pop(Top, &value);

        if (count % 2 == 0) {push(First, value);}
        else {push(Second, value);}

        count++;
    }
}


void mergeStacks(Elem **First, Elem **Second, Elem **Result) {
    Elem *Temp = NULL;
    long value;

    while (*First != NULL && *Second != NULL) {
        if ((*First)->inf > (*Second)->inf) {pop(First, &value);}
        else {pop(Second, &value);}
        push(&Temp, value);
    }

    while (*First != NULL) {
        pop(First, &value);
        push(&Temp, value);
    }

    while (*Second != NULL) {
        pop(Second, &value);
        push(&Temp, value);
    }

    while (Temp != NULL) {
        pop(&Temp, &value);
        push(Result, value);
    }
}

void mergeSort(Elem **Top) {
    Elem *First = NULL;
    Elem *Second = NULL;
    Elem *Result = NULL;

    if (*Top == NULL || (*Top)->link == NULL) {return;}

    splitStack(Top, &First, &Second);

    mergeSort(&First);
    mergeSort(&Second);

    mergeStacks(&First, &Second, &Result);

    *Top = Result;
}