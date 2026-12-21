#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "stack.h"

void initStack(Stack *stack) {
    stack->top = NULL;
}

int push(Stack *stack, long value) {
    Elem *p = (Elem*)malloc(sizeof(Elem));

    if (p == NULL) {return -1;}

    p->inf = value;
    p->link = stack->top;
    stack->top = p;

    return 0;
}

int pop(Stack *stack, long *value) {
    Elem *p = stack->top;

    *value = p->inf;
    stack->top = p->link;
    free(p);

    return 0;
}

int stackToString(Stack *stack, char *str) {
    Stack temp;
    long value;
    char *position;

    initStack(&temp);

    while (stack->top != NULL) {
        pop(stack, &value);

        if (push(&temp, value) == -1) {
            freeStack(&temp);
            return -1;
        }
    }

    position = str;

    while (temp.top != NULL) {
        pop(&temp, &value);

        position += sprintf(position, "%ld ", value);

        if (push(stack, value) == -1) {
            freeStack(&temp);
            str[0] = '\0';
            return -1;
        }
    }

    return 0;
}

void printStack(Stack *stack) {
    char str[40];

    if (stackToString(stack, str) == -1) {
        printf("Ошибка преобразования стека.\n");
        return;
    }

    printf("%s\n", str);
}

int writeStack(FILE *fp, Stack *stack) {
    char str[40];

    if (fp == NULL) {return -1;}

    if (stackToString(stack, str) == -1) {return -1;}

    fprintf(fp, "%s\n", str);

    return 0;
}

int readStack(char *filename, Stack *stack) {
    FILE *fp;
    long value;
    int result;

    fp = fopen(filename, "r");

    if (fp == NULL) {
        printf("Ошибка открытия файла %s\n", filename);
        return -1;
    }

    while ((result = fscanf(fp, "%ld", &value)) == 1) {
        if (push(stack, value) != 0) {
            printf("Ошибка выделения памяти\n");
            freeStack(stack);
            fclose(fp);
            return -1;
        }
    }

    if (result != EOF) {
        printf("Ошибка чтения файла %s\n", filename);
        freeStack(stack);
        fclose(fp);
        return -1;
    }

    fclose(fp);
    return 0;
}

void freeStack(Stack *stack) {
    long value;

    while (stack->top != NULL) {
        pop(stack, &value);
    }
}