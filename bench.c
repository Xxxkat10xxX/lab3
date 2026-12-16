#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <direct.h>
#include <windows.h>
#include "stack.h"
#include "sort.h"
#include "io.h"
#include "bench.h"

Elem *stack_copy(Elem *src)
{
    Elem *tmp = NULL;
    Elem *dst = NULL;
    Elem *p;
    int x;
    int ok = 1;

    // первый проход даёт копию в обратном порядке
    while (ok && src != NULL) {
        p = stack_push(tmp, src->val);
        if (p == NULL) {
            ok = 0;
        } else {
            tmp = p;
            src = src->link;
        }
    }
    // второй проход переворачивает её ещё раз
    while (ok && tmp != NULL) {
        tmp = stack_pop(tmp, &x);
        p = stack_push(dst, x);
        if (p == NULL)
            ok = 0;
        else
            dst = p;
    }
    // не хватило памяти: освобождаем обе копии
    if (!ok) {
        while (tmp != NULL)
            tmp = stack_pop(tmp, &x);
        while (dst != NULL)
            dst = stack_pop(dst, &x);
    }
    return dst;
}

double measure(int method, Elem *src)
{
    Elem *work = stack_copy(src);
    LARGE_INTEGER freq, t0, t1;
    int x;

    if (work == NULL)
        return -1;
    // частота счётчика: сколько тиков в секунду
    QueryPerformanceFrequency(&freq);
    // засекаем только сортировку, копирование сделано до замера
    QueryPerformanceCounter(&t0);
    if (method == 1)
        work = insertion_sort(work);
    else
        work = merge_sort(work);
    QueryPerformanceCounter(&t1);
    while (work != NULL)
        work = stack_pop(work, &x);
    // тики в миллисекунды
    return (t1.QuadPart - t0.QuadPart) * 1000.0 / freq.QuadPart;
}

int bench_run(double *t_ins, double *t_merge)
{
    char *name = (char *)malloc(32 * sizeof(char));
    int i, j, k, n, r, v, x;
    int res = BENCH_OK;
    Elem *src;
    FILE *f;

    if (name == NULL)
        return BENCH_NOMEM;
    srand((unsigned)time(NULL));
    _mkdir("tests");
    for (k = 0; k < BENCH_KINDS && res == BENCH_OK; k++) {
        for (i = 0; i < BENCH_COUNT && res == BENCH_OK; i++) {
            n = BENCH_STEP * (i + 1);
            sprintf(name, "tests/%s_%d.txt", k == 0 ? "random" : k == 1 ? "asc" : "desc", n);
            // тестовый файл создаём, только если его ещё нет
            f = fopen(name, "r");
            if (f == NULL) {
                f = fopen(name, "w");
                if (f == NULL) {
                    res = BENCH_FILE;
                    continue;
                }
                for (j = 0; j < n; j++) {
                    // случайные числа от -10000 до 10000, либо 0, 1, 2 ..., либо n, n - 1 ...
                    if (k == 0)
                        v = rand() % 20001 - 10000;
                    else if (k == 1)
                        v = j;
                    else
                        v = n - j;
                    fprintf(f, "%d ", v);
                }
                fprintf(f, "\n");
                fclose(f);
                f = fopen(name, "r");
            }
            src = read_numbers(f, &r);
            fclose(f);
            if (r == READ_NOMEM) {
                res = BENCH_NOMEM;
            } else if (r != READ_OK) {
                res = BENCH_FILE;
            } else {
                *(t_ins + k * BENCH_COUNT + i) = measure(1, src);
                *(t_merge + k * BENCH_COUNT + i) = measure(2, src);
                if (*(t_ins + k * BENCH_COUNT + i) < 0 || *(t_merge + k * BENCH_COUNT + i) < 0)
                    res = BENCH_NOMEM;
            }
            while (src != NULL)
                src = stack_pop(src, &x);
        }
    }
    free(name);
    if (res != BENCH_OK)
        return res;
    // результаты для графика, их читает plot.py
    f = fopen("results.csv", "w");
    if (f == NULL)
        return BENCH_CSV;
    fprintf(f, "kind,n,insertion_ms,merge_ms\n");
    for (k = 0; k < BENCH_KINDS; k++)
        for (i = 0; i < BENCH_COUNT; i++)
            fprintf(f, "%d,%d,%.3f,%.3f\n", k, BENCH_STEP * (i + 1),
                    *(t_ins + k * BENCH_COUNT + i), *(t_merge + k * BENCH_COUNT + i));
    fclose(f);
    return BENCH_OK;
}
