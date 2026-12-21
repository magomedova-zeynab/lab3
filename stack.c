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

char *stackToString(Stack *stack) {
    Stack temp;
    long value;
    char *str;
    char *position;

    initStack(&temp);

    while (stack->top != NULL) {
        pop(stack, &value);

        if (push(&temp, value) == -1) {
            freeStack(&temp);
            return NULL;
        }
    }

    str = (char*)malloc(40);

    if (str == NULL) {
        freeStack(&temp);
        return NULL;
    }

    position = str;

    while (temp.top != NULL) {
        pop(&temp, &value);

        position += sprintf(position, "%ld ", value);

        if (push(stack, value) == -1) {
            free(str);
            freeStack(&temp);
            return NULL;
        }
    }

    return str;
}

void printStack(Stack *stack) {
    char *str = stackToString(stack);

    if (str == NULL) {
        printf("Ошибка выделения памяти.\n");
        return;
    }

    printf("%s\n", str);
    free(str);
}

int writeStack(FILE *fp, Stack *stack) {
    char *str = stackToString(stack);

    if (str == NULL || fp == NULL) {
        free(str);
        return -1;
    }

    fprintf(fp, "%s\n", str);
    free(str);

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