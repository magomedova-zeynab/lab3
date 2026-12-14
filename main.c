#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>
#include "stack.h"
#include "insertion_sort.h"
#include "merge_sort.h"

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[50];

    if (argc == 1) {
        char choice_line[10];
        Elem *stack = NULL;
        char *position;
        char *end;
        long value;
        int count = 0;
        int choice;

        printf("Введите последовательность чисел через пробел:\n");

        if (fgets(line, sizeof(line), stdin) == NULL) {
            printf("Ошибка ввода\n");
            return 1;
        }

        position = line;

        while (*position != '\0' && *position != '\n') {
            while (*position == ' ' || *position == '\t') {position++;}

            if (*position == '\0' || *position == '\n') {break;}

            value = strtol(position, &end, 10);

            if (position == end || value < LONG_MIN || value > LONG_MAX) {
                printf("Ошибка: некорректный ввод\n");
                freeStack(&stack);
                return 1;
            }

            if (push(&stack, value) != STACK_SUCCESS) {
                printf("Ошибка выделения памяти\n");
                freeStack(&stack);
                return 1;
            }

            count++;
            position = end;
        }

        if (count == 0) {
            printf("Последовательность пуста\n");
            freeStack(&stack);
            return 1;
        }

        printf("Стек успешно создан. Количество элементов: %d\n", count);

        printf("\nИсходная последовательность:\n");
        printStack(&stack);

        printf("\nВыберите метод сортировки:\n");
        printf("1 — Сортировка вставками\n");
        printf("2 — Сортировка слиянием\n");
        printf("Ваш выбор: ");

        if (fgets(choice_line, sizeof(choice_line), stdin) == NULL) {
            printf("Ошибка ввода\n");
            freeStack(&stack);
            return 1;
        }

        position = choice_line;

        while (*position == ' ' || *position == '\t') {position++;}

        choice = (int)strtol(position, &end, 10);

        while (*end == ' ' || *end == '\t' || *end == '\n') {end++;}

        if (position == end || *end != '\0' || (choice != 1 && choice != 2)) {
            printf("Ошибка: неверный выбор сортировки\n");
            freeStack(&stack);
            return 1;
        }

        fp = fopen("lab3.txt", "a");

        if (fp == NULL) {
            printf("Не удалось открыть файл lab3.txt\n");
            freeStack(&stack);
            return 1;
        }

        writeStack(fp, &stack);

        if (choice == 1) {
            insertion_sort(&stack);
            printf("\nОтсортированная последовательность (сортировка вставками):\n");
        }
        else {
            mergeSort(&stack);
            printf("\nОтсортированная последовательность (сортировка слиянием):\n");
        }

        printStack(&stack);
        writeStack(fp, &stack);

        if (fclose(fp) != 0) {
            printf("Ошибка при закрытии файла\n");
            freeStack(&stack);
            return 1;
        }

        freeStack(&stack);
    }
    else if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        char previous[30] = "";
        char last[30] = "";

        fp = fopen(argv[2], "r");

        if (fp == NULL) {
            printf("Не удалось открыть файл %s\n", argv[2]);
            return 1;
        }

        while (fgets(line, sizeof(line), fp) != NULL) {
            strcpy(previous, last);
            strcpy(last, line);
        }

        printf("Последние две последовательности:\n");
        printf("%s", previous);
        printf("%s", last);

        if (fclose(fp) != 0) {
            printf("\nОшибка при закрытии файла\n");
            return 1;
        }
    }
    else {
        printf("Ошибка: неверные аргументы\n");
        return 1;
    }

    return 0;
}