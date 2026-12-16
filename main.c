#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <io.h>
#include "stack.h"
#include "sort.h"
#include "io.h"
#include "bench.h"

void show_file(char *filename);
Elem *ask_numbers(char *prompt, int *r);
int ask_int(char *prompt, int lo, int hi, int *val);
int run_once(void);
void run_bench(void);

int main(int argc, char **argv)
{
    int again = 1;

    setup_console();
    if (argc == 3 && strcmp(*(argv + 1), "--file") == 0)
        show_file(*(argv + 2));
    else if (argc == 2 && strcmp(*(argv + 1), "--bench") == 0)
        run_bench();
    else if (argc > 1)
        printf("Использование: lab3, lab3 --file <файл> или lab3 --bench\n");
    else
        while (again && run_once())
            if (!ask_int("\nПовторить? (1 - да, 0 - нет): ", 0, 1, &again))
                again = 0;
    return 0;
}

void show_file(char *filename)
{
    Elem *orig = NULL;
    Elem *sorted = NULL;
    char *a = NULL;
    char *b = NULL;
    int r, x;
    FILE *f = fopen(filename, "r");

    if (f == NULL) {
        printf("Ошибка: не удалось открыть файл\n");
        return;
    }
    // в файле две строки: исходный ряд и отсортированный
    orig = read_numbers(f, &r);
    if (r == READ_OK)
        sorted = read_numbers(f, &r);
    if (r == READ_OK) {
        a = stack_print(orig);
        b = stack_print(sorted);
        if (a == NULL || b == NULL)
            printf("Ошибка: недостаточно памяти\n");
        else
            printf("Предыдущий введённый ряд: %s\nОтсортированный ряд: %s\n", a, b);
    } else {
        printf("Ошибка: в файле нужны две строки целых чисел\n");
    }
    fclose(f);
    while (orig != NULL)
        orig = stack_pop(orig, &x);
    while (sorted != NULL)
        sorted = stack_pop(sorted, &x);

    free(a);
    free(b);
}

Elem *ask_numbers(char *prompt, int *r)
{
    Elem *t;

    while (1) {
        printf("%s", prompt);
        t = read_numbers(stdin, r);
        // ввод из файла кончился - выходим, в консоли спрашиваем снова
        if (*r != READ_EOF || (feof(stdin) && !_isatty(_fileno(stdin))))
            return t;
        // сбрасываем флаг eof, иначе fscanf больше ничего не прочитает
        clearerr(stdin);
        printf("\nВведён EOF, пропускаю\n");
    }
}

int ask_int(char *prompt, int lo, int hi, int *val)
{
    Elem *t;
    int r, x;

    while (1) {
        t = ask_numbers(prompt, &r);
        if (r == READ_EOF)
            return 0;
        if (r == READ_OK) {
            // снимаем число сразу в *val
            t = stack_pop(t, val);
            // число должно быть одно и в диапазоне
            if (t == NULL && *val >= lo && *val <= hi)
                return 1;
            while (t != NULL)
                t = stack_pop(t, &x);
        }
        printf("Ошибка: введите одно целое число от %d до %d\n", lo, hi);
    }
}

int run_once(void)
{
    Elem *st;
    char *a;
    char *b;
    int method, r, x;

    st = ask_numbers("\nВведите целые числа через пробел: ", &r);
    // eof из файла: вводить больше нечего
    if (r == READ_EOF)
        return 0;
    if (r != READ_OK) {
        printf("Ошибка: %s\n", read_error(r));
        return 1;
    }
    printf("Стек составлен, вершина стека: %d\n", st->val);
    if (!ask_int("Метод сортировки (1 - прямое включение, 2 - слияние): ", 1, 2, &method)) {
        while (st != NULL)
            st = stack_pop(st, &x);
        return 0;
    }
    // строку исходного ряда берём до сортировки
    a = stack_print(st);
    // сортировка возвращает новую вершину
    if (method == 2)
        st = merge_sort(st);
    else
        st = insertion_sort(st);
    b = stack_print(st);
    while (st != NULL)
        st = stack_pop(st, &x);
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

void run_bench(void)
{
    double *t_ins = (double *)malloc(BENCH_KINDS * BENCH_COUNT * sizeof(double));
    double *t_merge = (double *)malloc(BENCH_KINDS * BENCH_COUNT * sizeof(double));
    int i, k;
    int r = BENCH_NOMEM;

    if (t_ins != NULL && t_merge != NULL) {
        printf("Идёт замер, подождите\n");
        r = bench_run(t_ins, t_merge);
    }
    if (r == BENCH_NOMEM)
        printf("Ошибка: недостаточно памяти\n");
    if (r == BENCH_FILE)
        printf("Ошибка: не удалось создать или прочитать тестовый файл в папке tests\n");
    if (r == BENCH_CSV)
        printf("Ошибка: не удалось записать файл results.csv\n");
    if (r == BENCH_OK) {
        for (k = 0; k < BENCH_KINDS; k++) {
            printf("\n%s\n", k == 0 ? "Случайный ряд" : k == 1 ? "Ряд по возрастанию" : "Ряд по убыванию");
            printf("         n   прямое включение, мс         слияние, мс\n");
            for (i = 0; i < BENCH_COUNT; i++)
                printf("%10d %22.3f %19.3f\n", BENCH_STEP * (i + 1),
                       *(t_ins + k * BENCH_COUNT + i), *(t_merge + k * BENCH_COUNT + i));
        }
        system("py plot.py");
    }
    free(t_ins);
    free(t_merge);
}
