#include <stdio.h>
#include <string.h>
#include <limits.h>
#include <io.h>
#include "stack.h"
#include "sort.h"
#include "io.h"

void show_file(char *filename)
{
    Elem *orig = NULL;
    Elem *sorted = NULL;
    FILE *f = fopen(filename, "r");

    if (f == NULL) {
        printf("Ошибка: не удалось открыть файл\n");
        return;
    }
    if (read_numbers(f, &orig) == READ_OK && read_numbers(f, &sorted) == READ_OK) {
        printf("Предыдущий введённый ряд: ");
        stack_print(stdout, &orig);
        printf("\nОтсортированный ряд: ");
        stack_print(stdout, &sorted);
        printf("\n");
    } else {
        printf("Ошибка: в файле нужны две строки целых чисел\n");
    }
    fclose(f);
    stack_clear(&orig);
    stack_clear(&sorted);
}

int eof_skip(void)
{
    if (feof(stdin) && !_isatty(_fileno(stdin)))
        return 0;
    clearerr(stdin);
    printf("\nВведён EOF, пропускаю\n");
    return 1;
}

int ask_int(char *prompt, int lo, int hi, int *val)
{
    Elem *t = NULL;
    int r, ok;

    while (1) {
        printf("%s", prompt);
        r = read_numbers(stdin, &t);
        if (r == READ_EOF) {
            if (!eof_skip())
                return 0;
            continue;
        }
        ok = 0;
        if (r == READ_OK) {
            *val = stack_pop(&t);
            ok = t == NULL && *val >= lo && *val <= hi;
            stack_clear(&t);
        }
        if (ok)
            return 1;
        printf("Ошибка: введите одно целое число от %d до %d\n", lo, hi);
    }
}

int run_once(void)
{
    Elem *st = NULL;
    int method, r;

    while (1) {
        printf("\nВведите целые числа через пробел: ");
        r = read_numbers(stdin, &st);
        if (r != READ_EOF || !eof_skip())
            break;
    }

    if (r == READ_EOF)
        return 0;
    if (r == READ_EMPTY)
        printf("Ошибка: пустая строка\n");
    if (r == READ_ERROR)
        printf("Ошибка: допускаются только целые числа через пробел\n");
    if (r == READ_OVERFLOW)
        printf("Ошибка: число вне диапазона от %d до %d\n", INT_MIN, INT_MAX);
    if (r == READ_NOMEM)
        printf("Ошибка: недостаточно памяти\n");
    if (r != READ_OK)
        return 1;

    printf("Стек составлен, вершина стека: %d\n", st->val);
    if (!ask_int("Метод сортировки (1 - прямое включение, 2 - слияние): ", 1, 2, &method)) {
        stack_clear(&st);
        return 0;
    }
    printf("Исходный ряд: ");
    stack_print(stdout, &st);
    save_stack("data.txt", &st, "w");
    if (method == 2)
        merge_sort(&st, 1);
    else
        insertion_sort(&st);
    printf("\nОтсортированный ряд: ");
    stack_print(stdout, &st);
    save_stack("data.txt", &st, "a");
    printf("\nРяды записаны в файл data.txt\n");
    stack_clear(&st);
    return 1;
}

int main(int argc, char **argv)
{
    int again = 1;

    setup_console();
    setvbuf(stdout, NULL, _IONBF, 0);
    if (argc == 3 && strcmp(*(argv + 1), "--file") == 0)
        show_file(*(argv + 2));
    else if (argc > 1)
        printf("Использование: lab3 или lab3 --file <файл>\n");
    else
        while (again && run_once())
            if (!ask_int("\nПовторить? (1 - да, 0 - нет): ", 0, 1, &again))
                again = 0;
    return 0;
}
