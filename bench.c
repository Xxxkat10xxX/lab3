#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <direct.h>
#include <windows.h>
#include "stack.h"
#include "sort.h"
#include "io.h"
#include "bench.h"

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
// время одной сортировки в мс пишет в *ms, возвращает код BENCH_*
int measure(int method, char *name, int rows, double *ms)
{
    Stack *work;
    FILE *f = fopen(name, "r");
    LARGE_INTEGER freq, t0, t1;
    int k, x;
    int r = READ_OK;

    if (f == NULL)
        return BENCH_FILE;
    work = (Stack *)malloc(rows * sizeof(Stack));
    if (work == NULL) {
        fclose(f);
        return BENCH_NOMEM;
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
        return BENCH_NOMEM;
    if (r != READ_OK)
        return BENCH_FILE;
    return BENCH_OK;
}

int bench_size(int i)
{
    int n = BENCH_MIN;

    while (i > 0) {
        n = n + n / 6 + 1;
        i--;
    }
    return n;
}

int bench_run(double *t_ins, double *t_merge)
{
    char *name = (char *)malloc(32 * sizeof(char));
    int i, k, n, rows, reps;
    int res = BENCH_OK;
    double t;
    FILE *f;

    if (name == NULL)
        return BENCH_NOMEM;
    srand((unsigned)time(NULL));
    _mkdir("tests");
    for (i = 0; i < BENCH_COUNT && res == BENCH_OK; i++) {
        n = bench_size(i);
        rows = BENCH_WORK / n;
        if (rows < 1)
            rows = 1;
        sprintf(name, "tests/random_%d.txt", n);
        // тестовый файл создаём, только если его ещё нет
        f = fopen(name, "r");
        if (f != NULL)
            fclose(f);
        else if (!make_test(name, n, rows))
            res = BENCH_FILE;
        // на малых n замер повторяется, берётся наименьшее время: в нём меньше всего
        // помех от системы, которые только добавляют время
        reps = 1;
        if (n <= BENCH_REPEAT_N)
            reps = BENCH_REPEAT;
        for (k = 0; k < reps && res == BENCH_OK; k++) {
            res = measure(1, name, rows, &t);
            if (res == BENCH_OK && (k == 0 || t < *(t_ins + i)))
                *(t_ins + i) = t;
            if (res == BENCH_OK)
                res = measure(2, name, rows, &t);
            if (res == BENCH_OK && (k == 0 || t < *(t_merge + i)))
                *(t_merge + i) = t;
        }
    }
    free(name);
    if (res != BENCH_OK)
        return res;
    f = fopen("results.csv", "w");
    if (f == NULL)
        return BENCH_CSV;
    fprintf(f, "n,insertion_ms,merge_ms\n");
    for (i = 0; i < BENCH_COUNT; i++)
        fprintf(f, "%d,%.4f,%.4f\n", bench_size(i), *(t_ins + i), *(t_merge + i));
    fclose(f);
    return BENCH_OK;
}
