#include <stdio.h>
#include <time.h>
#include "stack.h"
#include "insertion_sort.h"
#include "merge_sort.h"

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

int main() {
    char *files[] = {
        "tests/test_10.txt",
        "tests/test_50.txt",
        "tests/test_100.txt",
        "tests/test_200.txt",
        "tests/test_500.txt",
        "tests/test_1000.txt",
        "tests/test_2000.txt",
        "tests/test_5000.txt",
        "tests/test_10000.txt"
    };

    int sizes[] = {10, 50, 100, 200, 500, 1000, 2000, 5000, 10000};
    int count = 8;
    int i;

    Stack stack1;
    Stack stack2;

    clock_t start, end;
    double insertionTime;
    double mergeTime;

    FILE *fp;

    fp = fopen("results.csv", "w");

    if (fp == NULL) {
        printf("Ошибка создания results.csv\n");
        return 1;
    }

    fprintf(fp, "size,insertion_sort,merge_sort\n");

    for (i = 0; i < count; i++) {
        stack1.top = NULL;
        stack2.top = NULL;

        if (readStack(files[i], &stack1) != 0 ||
            readStack(files[i], &stack2) != 0) {
            freeStack(&stack1);
            freeStack(&stack2);
            fclose(fp);
            return 1;
        }

        start = clock();
        if (insertionSort(&stack1) != 0) {
            printf("Ошибка сортировки вставками\n");
            freeStack(&stack1);
            freeStack(&stack2);
            fclose(fp);
            return 1;
        }
        end = clock();

        insertionTime = (double)(end - start) / CLOCKS_PER_SEC;

        start = clock();
        if (mergeSort(&stack2) != 0) {
            printf("Ошибка сортировки слиянием\n");
            freeStack(&stack1);
            freeStack(&stack2);
            fclose(fp);
            return 1;
        }
        end = clock();

        mergeTime = (double)(end - start) / CLOCKS_PER_SEC;

        fprintf(fp, "%d,%.8f,%.8f\n",
                sizes[i], insertionTime, mergeTime);

        printf("Размер: %d | Вставками: %.8f | Слиянием: %.8f\n",
               sizes[i], insertionTime, mergeTime);

        freeStack(&stack1);
        freeStack(&stack2);
    }

    fclose(fp);

    printf("\nРезультаты записаны в results.csv\n");

    return 0;
}