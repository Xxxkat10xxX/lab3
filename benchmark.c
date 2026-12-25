#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <direct.h>
#include <windows.h>
#include "stack.h"
#include "sort.h"
#include "io.h"
#include "benchmark.h"

// создаёт тестовый файл: rows строк по n случайных чисел от -10000 до 10000
int make_test(char *name, int n, int rows)
{
    FILE *f = fopen(name, "w");
    int j, k;

    if (f == NULL)
        return 0;
    for (k = 0; k < rows; k++) {
        for (j = 0; j < n; j++)
            fprintf(f, "%d ", rand() % 20001 - 10000);
        fprintf(f, "\n");
    }
    fclose(f);
    return 1;
}

// открывает файл, читает все его строки в стеки и сортирует их одним замером
// время одной сортировки в мс пишет в *ms, возвращает код BENCHMARK_*
int measure(int method, char *name, int rows, double *ms)
{
    Stack *work;
    FILE *f = fopen(name, "r");
    LARGE_INTEGER freq, t0, t1;
    int k, x;
    int r = READ_OK;

    if (f == NULL)
        return BENCHMARK_FILE;
    work = (Stack *)malloc(rows * sizeof(Stack));
    if (work == NULL) {
        fclose(f);
        return BENCHMARK_NOMEM;
    }
    for (k = 0; k < rows; k++)
        (work + k)->Top = NULL;
    // каждый метод читает файл заново, поэтому копировать строки не нужно
    for (k = 0; k < rows && r == READ_OK; k++)
        r = read_numbers(f, work + k);
    fclose(f);
    if (r == READ_OK) {
        // частота счётчика: сколько тиков в секунду
        QueryPerformanceFrequency(&freq);
        // засекаем только сортировки, чтение файла сделано до замера
        QueryPerformanceCounter(&t0);
        for (k = 0; k < rows; k++) {
            if (method == 1)
                insertion_sort(work + k);
            else
                merge_sort(work + k);
        }
        QueryPerformanceCounter(&t1);
        // тики в миллисекунды на одну строку
        *ms = (t1.QuadPart - t0.QuadPart) * 1000.0 / freq.QuadPart / rows;
    }
    for (k = 0; k < rows; k++)
        while ((work + k)->Top != NULL)
            stack_pop(work + k, &x);
    free(work);
    if (r == READ_NOMEM)
        return BENCHMARK_NOMEM;
    if (r != READ_OK)
        return BENCHMARK_FILE;
    return BENCHMARK_OK;
}

int benchmark_size(int i)
{
    int n = BENCHMARK_MIN;

    while (i > 0) {
        n = n + n / 6 + 1;
        i--;
    }
    return n;
}

int benchmark_run(double *t_ins, double *t_merge)
{
    char *name = (char *)malloc(32 * sizeof(char));
    int i, k, n, rows;
    int res = BENCHMARK_OK;
    double a, b;
    FILE *f;
    FILE *csv;

    if (name == NULL)
        return BENCHMARK_NOMEM;
    csv = fopen("results.csv", "w");
    if (csv == NULL) {
        free(name);
        return BENCHMARK_CSV;
    }
    fprintf(csv, "n,insertion_ms,merge_ms\n");
    srand((unsigned)time(NULL));
    _mkdir("tests");
    for (i = 0; i < BENCHMARK_COUNT && res == BENCHMARK_OK; i++) {
        n = benchmark_size(i);
        rows = BENCHMARK_WORK / n;
        if (rows < 1)
            rows = 1;
        sprintf(name, "tests/random_%d.txt", n);
        // тестовый файл создаём, только если его ещё нет
        f = fopen(name, "r");
        if (f != NULL)
            fclose(f);
        else if (!make_test(name, n, rows))
            res = BENCHMARK_FILE;
        // замер повторяется BENCHMARK_REPEAT раз, каждый повтор идёт в results.csv
        // отдельной строкой, а в t_ins и t_merge копится среднее для таблицы
        *(t_ins + i) = 0;
        *(t_merge + i) = 0;
        for (k = 0; k < BENCHMARK_REPEAT && res == BENCHMARK_OK; k++) {
            res = measure(1, name, rows, &a);
            if (res == BENCHMARK_OK)
                res = measure(2, name, rows, &b);
            if (res == BENCHMARK_OK) {
                fprintf(csv, "%d,%.6f,%.6f\n", n, a, b);
                *(t_ins + i) += a / BENCHMARK_REPEAT;
                *(t_merge + i) += b / BENCHMARK_REPEAT;
            }
        }
    }
    free(name);
    fclose(csv);
    return res;
}
