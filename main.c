#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "stack.h"
#include "io.h"
#include "bench.h"

void show_file(char *filename);
void run_bench(void);

int main(int argc, char **argv)
{
    setup_console();
    if (argc == 3 && strcmp(*(argv + 1), "--file") == 0)
        show_file(*(argv + 2));
    else if (argc == 1)
        run_bench();
    else
        printf("Использование: lab3 или lab3 --file <файл>\n");
    return 0;
}

void show_file(char *filename)
{
    Stack orig, sorted;
    char *a = NULL;
    char *b = NULL;
    int r, x;
    FILE *f = fopen(filename, "r");

    if (f == NULL) {
        printf("Ошибка: не удалось открыть файл\n");
        return;
    }
    sorted.Top = NULL;
    // в файле две строки: исходный ряд и отсортированный
    r = read_numbers(f, &orig);
    if (r == READ_OK)
        r = read_numbers(f, &sorted);
    if (r == READ_OK) {
        a = stack_print(&orig);
        b = stack_print(&sorted);
        if (a == NULL || b == NULL)
            printf("Ошибка: недостаточно памяти\n");
        else
            printf("Предыдущий введённый ряд: %s\nОтсортированный ряд: %s\n", a, b);
    } else {
        printf("Ошибка: в файле нужны две строки целых чисел\n");
    }
    fclose(f);
    while (orig.Top != NULL)
        stack_pop(&orig, &x);
    while (sorted.Top != NULL)
        stack_pop(&sorted, &x);

    free(a);
    free(b);
}

void run_bench(void)
{
    double *t_ins = (void *)malloc(BENCH_COUNT * sizeof(double));
    double *t_merge = (void *)malloc(BENCH_COUNT * sizeof(double));
    int i;
    int r = BENCH_NOMEM;

    if (t_ins != NULL && t_merge != NULL) {
        printf("Идёт замер на случайных рядах, это может занять около минуты\n");
        r = bench_run(t_ins, t_merge);
    }
    if (r == BENCH_NOMEM)
        printf("Ошибка: недостаточно памяти\n");
    if (r == BENCH_FILE)
        printf("Ошибка: не удалось создать или прочитать тестовый файл в папке tests\n");
    if (r == BENCH_CSV)
        printf("Ошибка: не удалось записать файл results.csv\n");
    if (r == BENCH_OK) {
        printf("\n         n   прямое включение, мс         слияние, мс\n");
        for (i = 0; i < BENCH_COUNT; i++)
            printf("%10d %22.4f %19.4f\n", bench_size(i), *(t_ins + i), *(t_merge + i));
        system("py plot.py");
    }
    free(t_ins);
    free(t_merge);
}
