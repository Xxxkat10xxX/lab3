#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "stack.h"
#include "sort.h"
#include "io.h"
#include "benchmark.h"

void show_file(char *filename);
int ask_int(char *prompt, int lo, int hi, int *val);
int run_once(void);
void run_benchmark(void);

int main(int argc, char **argv)
{
    int again = 1;

    setup_console();
    if (argc == 3 && strcmp(*(argv + 1), "--file") == 0)
        show_file(*(argv + 2));
    else if (argc == 2 && strcmp(*(argv + 1), "--benchmark") == 0)
        run_benchmark();
    else if (argc > 1)
        printf("Использование: lab3, lab3 --file <файл> или lab3 --benchmark\n");
    else
        while (again && run_once())
            if (!ask_int("\nПовторить? (1 - да, 0 - нет): ", 0, 1, &again))
                again = 0;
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

int ask_int(char *prompt, int lo, int hi, int *val)
{
    Stack t;
    int r, x;

    while (1) {
        printf("%s", prompt);
        r = read_numbers(stdin, &t);
        if (r == READ_END)
            return 0;
        if (r == READ_OK) {
            // снимаем число сразу в *val
            stack_pop(&t, val);
            // число должно быть одно и в диапазоне
            if (t.Top == NULL && *val >= lo && *val <= hi)

                return 1;
            while (t.Top != NULL)
                stack_pop(&t, &x);
        }
        if (r == READ_INVALID)
            printf("Ошибка: %s\n", read_error(r));
        else
            printf("Ошибка: введите одно целое число от %d до %d\n", lo, hi);
    }
}

int run_once(void)
{
    Stack st;
    char *a;
    char *b;
    int method, r, x;

    printf("\nВведите целые числа через пробел: ");
    r = read_numbers(stdin, &st);
    // во входном файле строк больше нет
    if (r == READ_END)
        return 0;
    if (r != READ_OK) {
        printf("Ошибка: %s\n", read_error(r));
        return 1;
    }
    printf("Стек составлен, вершина стека: %d\n", st.Top->val);
    if (!ask_int("Метод сортировки (1 - прямое включение, 2 - слияние): ", 1, 2, &method)) {
        while (st.Top != NULL)
            stack_pop(&st, &x);
        return 0;
    }
    // строку исходного ряда берём до сортировки
    a = stack_print(&st);
    if (method == 2)
        merge_sort(&st);
    else
        insertion_sort(&st);
    b = stack_print(&st);
    while (st.Top != NULL)
        stack_pop(&st, &x);
    if (a == NULL || b == NULL) {
        printf("Ошибка: недостаточно памяти\n");
    } else {
        printf("Исходный ряд: %s\nОтсортированный ряд: %s\n", a, b);
        if (save_rows("data.txt", a, b))
            printf("Ряды записаны в файл data.txt\n");
        else
            printf("Ошибка: не удалось записать файл data.txt\n");
    }
    free(a);
    free(b);
    return 1;
}

void run_benchmark(void)
{
    double *t_ins = (double *)malloc(BENCHMARK_COUNT * sizeof(double));
    double *t_merge = (double *)malloc(BENCHMARK_COUNT * sizeof(double));
    int i;
    int r = BENCHMARK_NOMEM;

    if (t_ins != NULL && t_merge != NULL) {
        printf("Идёт замер на случайных рядах, это может занять около минуты\n");
        r = benchmark_run(t_ins, t_merge);
    }
    if (r == BENCHMARK_NOMEM)
        printf("Ошибка: недостаточно памяти\n");
    if (r == BENCHMARK_FILE)
        printf("Ошибка: не удалось создать или прочитать тестовый файл в папке tests\n");
    if (r == BENCHMARK_CSV)
        printf("Ошибка: не удалось записать файл results.csv\n");
    if (r == BENCHMARK_OK) {
        printf("\n         n   прямое включение, мс         слияние, мс\n");
        for (i = 0; i < BENCHMARK_COUNT; i++)
            printf("%10d %22.4f %19.4f\n", benchmark_size(i), *(t_ins + i), *(t_merge + i));
        system("py plot.py");
    }
    free(t_ins);
    free(t_merge);


}
