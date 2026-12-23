#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "stack.h"
#include "insertion_sort.h"
#include "merge_sort.h"

int stackToString(Stack *stack, char *str) {
    Stack temp;
    long value;
    char *position;

    temp.top = NULL;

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

    if (fp == NULL) {
        return -1;
    }

    if (stackToString(stack, str) == -1) {
        return -1;
    }

    fprintf(fp, "%s\n", str);

    return 0;
}

int main(int argc, char *argv[]) {
    Stack stack;
    FILE *fp;
    char line[40];
    char previous[40] = "";
    char last[40] = "";
    char *position;
    char *end;
    char *filename = NULL;
    long value;
    int choice;
    int repeat = 1;
    int error = 0;
    int fileMode = 0;

    stack.top = NULL;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--file") == 0) {
            if (fileMode == 1 || i + 1 >= argc) {
                printf("Некорректные аргументы командной строки.\n");
                return 1;
            }

            filename = argv[i + 1];
            fileMode = 1;
            i++;
        }
    }

    if (fileMode == 1) {
        fp = fopen(filename, "r");

        if (fp == NULL) {
            printf("Не удалось открыть файл.\n");
            return 1;
        }

        while (fgets(line, sizeof(line), fp) != NULL) {
            strcpy(previous, last);
            strcpy(last, line);
        }

        fclose(fp);

        if (previous[0] == '\0' || last[0] == '\0') {
            printf("В файле недостаточно данных.\n");
            return 1;
        }

        printf("Исходная последовательность:\n%s", previous);
        printf("Отсортированная последовательность:\n%s", last);

        return 0;
    }
    else {
        while (repeat == 1) {
            error = 0;

            printf("Введите последовательность чисел через пробел:\n");

            if (fgets(line, sizeof(line), stdin) == NULL) {
                printf("Ошибка ввода.\n");
                return 1;
            }

            position = line;

            while (*position != '\0') {
                while (*position == ' ' || *position == '\t' ||
                    *position == '\n' || *position == '\r') {
                    position++;
                }

                if (*position == '\0') {
                    break;
                }

                value = strtol(position, &end, 10);

                if (position == end || (*end != ' ' && *end != '\t' &&
                    *end != '\n' && *end != '\r' && *end != '\0')) {
                    printf("Некорректный ввод. Попробуйте ввести последовательность снова.\n");
                    freeStack(&stack);
                    error = 1;
                    break;
                }

                if (push(&stack, value) == -1) {
                    printf("Ошибка выделения памяти.\n");
                    freeStack(&stack);
                    return 1;
                }

                position = end;
            }

            if (error == 1) {
                continue;
            }

            if (stack.top == NULL) {
                printf("Последовательность не должна быть пустой. Попробуйте снова.\n");
                freeStack(&stack);
                continue;
            }

            choice = 0;

            while (choice != 1 && choice != 2) {
                printf("\nВыберите метод сортировки:\n");
                printf("1 — Сортировка прямыми включениями\n");
                printf("2 — Сортировка слиянием\n");
                printf("Ваш выбор: ");

                if (fgets(line, sizeof(line), stdin) == NULL) {
                    printf("Ошибка ввода.\n");
                    freeStack(&stack);
                    return 1;
                }

                if (strcmp(line, "1\n") == 0) {
                    choice = 1;
                }
                else if (strcmp(line, "2\n") == 0) {
                    choice = 2;
                }
                else {
                    printf("Некорректный выбор. Попробуйте ещё раз.\n");
                }
            }

            fp = fopen("lab3.txt", "a");

            if (fp == NULL) {
                printf("Не удалось открыть файл.\n");
                freeStack(&stack);
                return 1;
            }

            if (writeStack(fp, &stack) == -1) {
                printf("Ошибка записи в файл.\n");
                fclose(fp);
                freeStack(&stack);
                return 1;
            }

            if (choice == 1) {
                if (insertionSort(&stack) == -1) {
                    printf("Ошибка сортировки.\n");
                    fclose(fp);
                    freeStack(&stack);
                    return 1;
                }
            }
            else if (choice == 2) {
                if (mergeSort(&stack) == -1) {
                    printf("Ошибка сортировки.\n");
                    fclose(fp);
                    freeStack(&stack);
                    return 1;
                }
            }

            printf("\nОтсортированная последовательность:\n");
            printStack(&stack);

            if (writeStack(fp, &stack) == -1) {
                printf("Ошибка записи в файл.\n");
                fclose(fp);
                freeStack(&stack);
                return 1;
            }

            fclose(fp);

            printf("\nХотите повторить работу?\n");
            printf("1 — Да\n");
            printf("2 — Нет\n");
            printf("Ваш выбор: ");

            if (fgets(line, sizeof(line), stdin) == NULL) {
                printf("Не удалось считать строку.\n");
                freeStack(&stack);
                return 1;
            }

            if (strcmp(line, "1\n") == 0) {
                repeat = 1;
            }
            else if (strcmp(line, "2\n") == 0) {
                repeat = 0;
            }
            else {
                printf("Некорректный выбор. Программа завершена.\n");
                repeat = 0;
            }

            freeStack(&stack);
        }
    }

    return 0;
}