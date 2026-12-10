#include <stdio.h>
#include <string.h>
#include <limits.h>
#include "stack.h"
#include "sort.h"
#include "io.h"

void show_file(char *filename)
{
    Elem *orig = NULL;
    Elem *sorted = NULL;
    int r = load_rows(filename, &orig, &sorted);

    if (r == 0) {
        printf("Ошибка: не удалось открыть файл.\n");
    } else if (r < 0) {
        printf("Ошибка: в файле нужны две строки целых чисел.\n");
    } else {
        printf("Предыдущий введённый ряд: ");
        stack_print(stdout, &orig, 0);
        printf("Отсортированный ряд: ");
        stack_print(stdout, &sorted, 0);
    }
    stack_clear(&orig);
    stack_clear(&sorted);
}

int eof_skip(void)
{
    if (feof(stdin) && !stdin_is_console())
        return 0;
    clearerr(stdin);
    printf("\nВведён EOF, пропускаю.\n");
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
        printf("Ошибка: введите одно целое число от %d до %d.\n", lo, hi);
    }
}

int stack_menu(Elem **st)
{
    int choice, pos, val;

    while (1) {
        printf("\n1 - вывести стек\n2 - вставить элемент\n3 - удалить элемент\n"
               "4 - изменить элемент\n5 - отсортировать\n"
               "(номер элемента считается от дна: 1 - первый введённый)\n");
        if (!ask_int("Выбор: ", 1, 5, &choice))
            return 0;
        if (choice == 5)
            return 1;
        if (choice == 1) {
            stack_print(stdout, st, 1);
            continue;
        }
        if (!ask_int("Номер: ", 1, INT_MAX, &pos))
            return 0;
        if (choice != 3 && !ask_int("Значение: ", INT_MIN, INT_MAX, &val))
            return 0;
        if ((choice == 2 && stack_insert(st, pos, val))
            || (choice == 3 && stack_delete(st, pos))
            || (choice == 4 && stack_edit(st, pos, val)))
            printf("Готово.\n");
        else
            printf("Ошибка: нет элемента с номером %d.\n", pos);
    }
}

int run_once(void)
{
    Elem *st = NULL;
    int r;

    do {
        printf("\nВведите целые числа через пробел: ");
        r = read_numbers(stdin, &st);
    } while (r == READ_EOF && eof_skip());

    if (r == READ_EOF)
        return 0;
    if (r == READ_EMPTY)
        printf("Ошибка: пустая строка.\n");
    if (r == READ_ERROR)
        printf("Ошибка: допускаются только целые числа через пробел.\n");
    if (r == READ_OVERFLOW)
        printf("Ошибка: число вне диапазона от %d до %d.\n", INT_MIN, INT_MAX);
    if (r == READ_NOMEM)
        printf("Ошибка: недостаточно памяти.\n");
    if (r != READ_OK)
        return 1;

    printf("Стек составлен, вершина стека: %d\n", st->inf);
    if (!stack_menu(&st)) {
        stack_clear(&st);
        return 0;
    }
    printf("Исходный ряд: ");
    stack_print(stdout, &st, 0);
    save_stack("data.txt", &st, "w");
    insertion_sort(&st);
    printf("Отсортированный ряд: ");
    stack_print(stdout, &st, 0);
    save_stack("data.txt", &st, "a");
    printf("Ряды записаны в файл data.txt\n");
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
